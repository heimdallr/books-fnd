#pragma once

#include <memory>

#include <QStringList>

class QIODevice;
class QString;

namespace HomeCompa::ZipDetails {

enum class Format;
class IArchive;
class ProgressCallback;

} // namespace HomeCompa::ZipDetails

namespace HomeCompa::ZipDetails::SevenZip {

struct Archive
{
	static std::unique_ptr<IArchive> CreateReader(const QString& filename, std::shared_ptr<ProgressCallback> progress);
	static std::unique_ptr<IArchive> CreateReaderStream(QIODevice& stream, std::shared_ptr<ProgressCallback> progress);
	static std::unique_ptr<IArchive> CreateWriter(const QString& filename, Format, std::shared_ptr<ProgressCallback> progress, bool appendMode);
	static std::unique_ptr<IArchive> CreateWriterStream(QIODevice& stream, Format, std::shared_ptr<ProgressCallback> progress);
	static bool                      IsArchive(const QString& filename);
	static QStringList               GetTypes();
};

} // namespace HomeCompa::ZipDetails::SevenZip
