#pragma once

#include <expected>
#include <memory>

#include "zip/interface/ProgressCallback.h"
#include "zip/interface/format.h"
#include "zip/interface/stream.h"
#include "zip/interface/types.h"

#include "export/zip.h"

class QVariant;
class QDateTime;

namespace HomeCompa {

class IZip
{
public:
	class ProgressCallback : public ZipDetails::ProgressCallback
	{
	};

	using Format            = ZipDetails::Format;
	using Stream            = ZipDetails::Stream;
	using PropertyId        = ZipDetails::PropertyId;
	using CompressionLevel  = ZipDetails::CompressionLevel;
	using CompressionMethod = ZipDetails::CompressionMethod;

	static constexpr auto INVALID_INDEX = ZipDetails::INVALID_INDEX;

public:
	ZIP_EXPORT static std::shared_ptr<IZipFileController> CreateZipFileController();

	ZIP_EXPORT static Format  FormatFromString(const QString& str);
	ZIP_EXPORT static QString FormatToString(Format format);

	ZIP_EXPORT static bool        IsArchive(const QString& filename);
	ZIP_EXPORT static QStringList GetTypes();

public:
	virtual ~IZip() = default;

public:
	[[nodiscard]] virtual QStringList      GetFileNameList() const                     = 0;
	[[nodiscard]] virtual size_t           GetFileSize(const QString& filename) const  = 0;
	[[nodiscard]] virtual const QDateTime& GetFileTime(const QString& filename) const  = 0;
	[[nodiscard]] virtual size_t           GetFileIndex(const QString& filename) const = 0;

	[[nodiscard]] virtual std::unique_ptr<Stream>                 Read(const QString& filename) const = 0;
	[[nodiscard]] virtual std::unordered_map<QString, QByteArray> ReadAll() const                     = 0;

	[[nodiscard]] virtual std::expected<void, QString> Test() const noexcept = 0;

	virtual void SetProperty(PropertyId id, QVariant value)     = 0;
	virtual bool Write(const IZipFileProvider& zipFileProvider) = 0;

	virtual bool Remove(const std::vector<QString>& fileNames) = 0;
};

class ZIP_EXPORT Zip final : public IZip
{
public:
	explicit Zip(const QString& filename, std::shared_ptr<ProgressCallback> progress = {});
	explicit Zip(QIODevice& stream, std::shared_ptr<ProgressCallback> progress = {});
	Zip(const QString& filename, Format format, bool appendMode = false, std::shared_ptr<ProgressCallback> progress = {});
	Zip(QIODevice& stream, Format format, std::shared_ptr<ProgressCallback> progress = {});
	~Zip() override;

	[[nodiscard]] QStringList      GetFileNameList() const override;
	[[nodiscard]] size_t           GetFileSize(const QString& filename) const override;
	[[nodiscard]] const QDateTime& GetFileTime(const QString& filename) const override;
	[[nodiscard]] size_t           GetFileIndex(const QString& filename) const override;

	[[nodiscard]] std::unique_ptr<Stream>                 Read(const QString& filename) const override;
	[[nodiscard]] std::unordered_map<QString, QByteArray> ReadAll() const override;

	[[nodiscard]] std::expected<void, QString> Test() const noexcept override;

	void SetProperty(PropertyId id, QVariant value) override;
	bool Write(const IZipFileProvider& zipFileProvider) override;

	bool Remove(const std::vector<QString>& fileNames) override;

public:
	Zip(const Zip&) = delete;
	Zip(Zip&&) noexcept;
	Zip& operator=(const Zip&) = delete;
	Zip& operator=(Zip&&) noexcept;

private:
	class Impl;
	std::unique_ptr<Impl> m_impl;
};

} // namespace HomeCompa

ZIP_EXPORT std::ostream& operator<<(std::ostream& stream, HomeCompa::Zip::Format format);
