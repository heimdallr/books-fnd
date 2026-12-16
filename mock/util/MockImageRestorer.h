#pragma once

#include <gmock/gmock.h>

#include "util/ImageRestore.h"

namespace HomeCompa::Util::Test {

class MockImageRestorer : public IImageRestorer
{
public:
	MOCK_METHOD(
		QByteArray,
		PrepareToExport,
		(QIODevice & input, const QString& folder, const QString& fileName, const ISettings& settings, QString encoding, std::unique_ptr<const ExtractedBook> metadataReplacement),
		(const, override)
	);
	MOCK_METHOD(void, ExtractBookImages, (const QString& folder, const QString& fileName, const ISettings& settings, const ExtractBookImagesCallback& callback), (const, override));
};

static_assert(!std::is_abstract_v<MockImageRestorer>, "MockImageRestorer is abstract!");

}
