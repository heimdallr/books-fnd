#include "init.h"

#include <iostream>

#include <QCommandLineParser>
#include <QDir>
#include <QFile>
#include <QFileInfo>

#include <plog/Appenders/RollingFileAppender.h>
#include <plog/Formatters/TxtFormatter.h>

#include "LogAppender.h"
#include "QtLoHandler.h"
#include "log.h"

using namespace HomeCompa::Log;

namespace {

QString DEFAULT_LOG_PATH;

std::string CheckForAppend(QString path)
{
	const QFileInfo fileInfo(path);
	for (int i = 0;; path = fileInfo.dir().filePath(QString("%1_%2.%3").arg(fileInfo.completeBaseName()).arg(++i).arg(fileInfo.suffix())))
		if (QFile file(path); file.open(QIODevice::WriteOnly | QIODevice::Append))
			break;

	return path.toStdString();
}

template <class Formatter>
class ConsoleAppender : public plog::IAppender
{
private: // plog::IAppender
	void write(const plog::Record& record) override
	{
		(record.getSeverity() < plog::Severity::warning ? m_cerr : m_cout) << Formatter::format(record);
	}

private:
#if PLOG_CHAR_IS_UTF8
	std::ostream& m_cout = std::cout;
	std::ostream& m_cerr = std::cerr;
#else
	std::wostream& m_cout = std::wcout;
	std::wostream& m_cerr = std::wcerr;
#endif
};

class StubAppender : public plog::IAppender
{
private: // plog::IAppender
	void write(const plog::Record&) override
	{
	}
};

struct ConsoleTxtFormatter
{
	static plog::util::nstring format(const plog::Record& record)
	{
		tm t;
		plog::util::localtime_s(&t, &record.getTime().time);

		plog::util::nostringstream ss;
		ss << t.tm_year + 1900 << "-" << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_mon + 1 << PLOG_NSTR("-") << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_mday << PLOG_NSTR(" ");
		ss << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_hour << PLOG_NSTR(":") << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_min << PLOG_NSTR(":") << std::setfill(PLOG_NSTR('0'))
		   << std::setw(2) << t.tm_sec << PLOG_NSTR(".") << std::setfill(PLOG_NSTR('0')) << std::setw(3) << static_cast<int>(record.getTime().millitm) << PLOG_NSTR(" ");
		ss << std::setfill(PLOG_NSTR(' ')) << std::setw(1) << severityToString(record.getSeverity())[0] << PLOG_NSTR(" ");
		ss << PLOG_NSTR("[") << std::setfill(PLOG_NSTR('0')) << std::setw(6) << record.getTid() % 1000000 << PLOG_NSTR("] ");
		ss << PLOG_NSTR("[") << func(record.getFunc()) << PLOG_NSTR("#") << record.getLine() << PLOG_NSTR("] ");
		ss << record.getMessage() << PLOG_NSTR("\n");

		return ss.str();
	}

	static const char* func(const std::string_view src)
	{
		auto pos = src.rfind("::");
		if (pos == std::string_view::npos)
			return src.data();

		const auto src1 = src.substr(0, pos);
		pos             = src1.rfind("::");
		if (pos == std::string_view::npos)
			return src.data();

		return src.substr(pos + 2).data();
	}
};

std::unique_ptr<plog::IAppender> CreateAppender(QString path)
{
	if (path == LoggingInitializer::CONSOLE)
		return std::make_unique<ConsoleAppender<ConsoleTxtFormatter>>();

	if (path == LoggingInitializer::STUB)
		return std::make_unique<StubAppender>();

	if (path.isEmpty())
		path = DEFAULT_LOG_PATH;

	return std::make_unique<plog::RollingFileAppender<plog::TxtFormatter>>(CheckForAppend(path).data(), 1024ULL * 1024 * 1024, 10);
}

} // namespace

struct LoggingInitializer::Impl
{
	PropagateConstPtr<plog::IAppender> logAppenderImpl;
	LogAppender                        logAppender;
	QtLogHandler                       qtLogHandler;

	explicit Impl(const QString& path)
		: logAppenderImpl { CreateAppender(path) }
		, logAppender { logAppenderImpl.get() }
	{
	}
};

LoggingInitializer::LoggingInitializer(const QString& path)
	: m_impl(path)
{
}

LoggingInitializer::~LoggingInitializer() = default;

QString LoggingInitializer::AddLogFileOption(QCommandLineParser& parser, QString defaultPath)
{
	static constexpr auto LOG = "log";
	parser.addOption(
		{
			{ QString(LOG[0]), QString(LOG) },
			QString("Log file path or %1 for log to stdout/stderr").arg(CONSOLE),
			defaultPath
    }
	);
	DEFAULT_LOG_PATH = std::move(defaultPath);
	return LOG;
}
