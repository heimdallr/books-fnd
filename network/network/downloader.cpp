#include "downloader.h"

#include <ranges>

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>

#include "fnd/NonCopyMovable.h"

#include "log.h"

using namespace HomeCompa::Network;

namespace {

struct DownloadTask
{
	size_t                      id;
	QNetworkRequest             request;
	QNetworkReply::NetworkError errorCode { QNetworkReply::NetworkError::NoError };
	QString                     errorMessage;
	QDateTime                   receivedAt;
	size_t                      received { 0 };
	size_t                      prevReceived { 0 };
	IDownloader::OnFinish       finishCallback;
	IDownloader::OnProgress     progressCallback;
};

class Downloader final : public AbstractDownloader
{
	NON_COPY_MOVABLE(Downloader)

public:
	Downloader()
	{
		QObject::connect(&m_manager, &QNetworkAccessManager::finished, &m_manager, [](QNetworkReply* reply) {
			reply->deleteLater();
		});

		m_timeoutTimer.setSingleShot(false);
		m_timeoutTimer.setInterval(std::chrono::seconds(10));
		m_timeoutTimer.start();
		QObject::connect(&m_timeoutTimer, &QTimer::timeout, &m_manager, [this] {
			for (auto&& [reply, item] : m_replies)
				if (item.receivedAt.addSecs(30) < QDateTime::currentDateTime())
				{
					item.errorCode = QNetworkReply::NetworkError::TimeoutError;
					reply->abort();
				}
		});

#if QT_CONFIG(ssl)
		QObject::connect(&m_manager, &QNetworkAccessManager::sslErrors, &m_manager, [](QNetworkReply* reply, const QList<QSslError>& errors) {
			QStringList list;
			std::ranges::transform(errors, std::back_inserter(list), [](const auto& item) {
				return QString("%1 (%2)").arg(item.errorString()).arg(static_cast<int>(item.error()));
			});
			PLOGW << list.join(", ");
			reply->ignoreSslErrors(errors);
		});
#endif

		PLOGV << "Downloader created";
	}

	~Downloader() override
	{
		m_replies.clear();
		PLOGV << "Downloader destroyed";
	}

public:
	size_t Download(const QString& url, QIODevice& io, OnFinish callback, OnProgress progress, const Headers& headers) override
	{
		PLOGD << "downloading started: " << url;
		QNetworkRequest request(url);
		headers.SetToRequest(request);

		const auto   id = ++m_id;
		DownloadTask item { .id               = id,
		                    .request          = std::move(request),
		                    .receivedAt       = QDateTime::currentDateTime(),
		                    .finishCallback   = std::move(callback),
		                    .progressCallback = progress ? std::move(progress) : [](int64_t, int64_t, bool&) {
							} };
		Download(io, std::move(item));

		return id;
	}

private:
	void Download(QIODevice& io, DownloadTask downloadTask)
	{
		auto request = downloadTask.request;
		if (downloadTask.received > 0)
		{
			PLOGD << "downloading restarted: " << request.url().toString();

			downloadTask.prevReceived = downloadTask.received;
			downloadTask.errorCode    = QNetworkReply::NetworkError::NoError;
			downloadTask.errorMessage.clear();

			QByteArray rangeHeader = "bytes=" + QByteArray::number(downloadTask.prevReceived) + "-";
			request.setRawHeader("Range", rangeHeader);
		}
		auto* reply = m_manager.get(request);
		m_replies.try_emplace(reply, std::move(downloadTask));

		QObject::connect(reply, &QObject::destroyed, &m_manager, [this, &io, reply] {
			const auto it = m_replies.find(reply);
			if (it == m_replies.end())
				return;

			auto item = std::move(it->second);
			m_replies.erase(it);

			if (item.errorCode == QNetworkReply::NetworkError::NoError || item.received == item.prevReceived)
				return item.finishCallback(item.id, item.errorCode, item.errorMessage);

			QTimer::singleShot(2000, &m_manager, [&, item = std::move(item)]() mutable {
				Download(io, std::move(item));
			});
		});

		QObject::connect(reply, &QNetworkReply::readyRead, &m_manager, [&, reply] {
			if (const auto bytes = reply->readAll(); io.write(bytes) != bytes.size())
			{
				PLOGE << "write error";
			}
		});

		QObject::connect(reply, &QNetworkReply::errorOccurred, &m_manager, [this, reply](const QNetworkReply::NetworkError code) {
			auto error = reply->errorString();

			const auto it = m_replies.find(reply);
			assert(it != m_replies.end());

			auto&& item = it->second;
			PLOGE << QString("Download '%1' error: %2 %3").arg(item.request.url().toString()).arg(static_cast<int>(code)).arg(error);

			item.errorCode    = code;
			item.errorMessage = std::move(error);
			reply->deleteLater();
		});

		QObject::connect(reply, &QNetworkReply::downloadProgress, &m_manager, [this, reply](const qint64 bytesReceived, const qint64 bytesTotal) {
			const auto it = m_replies.find(reply);
			assert(it != m_replies.end());

			auto& item      = it->second;
			item.receivedAt = QDateTime::currentDateTime();
			item.received   = item.prevReceived + bytesReceived;

			bool stopped = false;
			item.progressCallback(static_cast<int64_t>(item.received), item.prevReceived + bytesTotal, stopped);
			if (stopped)
				reply->close();
		});
	}

private:
	size_t                                           m_id { 0 };
	std::unordered_map<QNetworkReply*, DownloadTask> m_replies;
	QNetworkAccessManager                            m_manager;
	QTimer                                           m_timeoutTimer;
};

} // namespace

std::unique_ptr<AbstractDownloader> AbstractDownloader::Create()
{
	return std::make_unique<Downloader>();
}
