#pragma once

#include <functional>
#include <memory>

#include "BookUtil.h"

#include "export/util.h"

class QByteArray;
class QImage;
class QIODevice;
class QString;

namespace HomeCompa {

class ISettings;
class Zip;

} // namespace HomeCompa

namespace HomeCompa::Util {

class IImageRestorer // NOLINT(cppcoreguidelines-special-member-functions)
{
public:
	using ExtractBookImagesCallback = std::function<bool(QString /*name*/, bool /*isCover*/, QByteArray /*body*/)>;

public:
	virtual ~IImageRestorer() = default;

public:
	virtual QByteArray
	PrepareToExport(QIODevice& input, const QString& folder, const QString& fileName, const ISettings& settings, QString encoding, std::unique_ptr<const ExtractedBook> metadataReplacement = {}) const = 0;
	virtual void ExtractBookImages(const QString& folder, const QString& fileName, const ISettings& settings, const ExtractBookImagesCallback& callback) const                                          = 0;
};

class UTIL_EXPORT ImageRestorer final : public IImageRestorer
{
public: // IImageRestorer
	QByteArray PrepareToExport(
		QIODevice&                           input,
		const QString&                       folder,
		const QString&                       fileName,
		const ISettings&                     settings,
		QString                              encoding,
		std::unique_ptr<const ExtractedBook> metadataReplacement = {}
	) const override;
	void ExtractBookImages(const QString& folder, const QString& fileName, const ISettings& settings, const ExtractBookImagesCallback& callback) const override;
};

} // namespace HomeCompa::Util
