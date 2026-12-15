#pragma once

#include <gmock/gmock.h>

#include "util/IExecutor.h"
#include "util/bookhash/flihash.h"

namespace HomeCompa::Util::Test {

class MockBookHasher : public IBookHasher
{
public:
	MOCK_METHOD(BookHashItem, GetHash, (const QString& archivesFolder, QString folder, const QString& file), (const, override));
	MOCK_METHOD(BookHashItem, GetHash, (DB::IDatabase & db, const QString& folder, const QString& file), (const, override));
	MOCK_METHOD(QByteArray, Serialize, (const BookHashItem& bookHashItem), (const, override));
	MOCK_METHOD(BookHashItem, Deserialize, (const QByteArray& bytes), (const, override));
	MOCK_METHOD(QStringList, Compare, (const BookHashItem& lhs, const BookHashItem& rhs), (const, override));
};

static_assert(!std::is_abstract_v<MockBookHasher>, "MockBookHasher is abstract!");

}
