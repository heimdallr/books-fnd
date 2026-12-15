#pragma once

#include <unordered_set>
#include <vector>

#include <QSize>
#include <QStringList>

#include "fnd/NonCopyMovable.h"
#include "fnd/memory.h"

#include "export/util.h"

namespace HomeCompa::DB {

class IDatabase;

}

namespace HomeCompa::Util {

using TextHistogram = std::vector<std::pair<size_t, QString>>;

struct HashParseResult
{
	QString                     id;
	QString                     isbn;
	QString                     title;
	QString                     hashText;
	QStringList                 hashSections;
	QString                     annotation;
	TextHistogram               hashValues;
	size_t                      count;
	size_t                      size;
	uint64_t                    simHash;
	std::unordered_set<QString> linkedImages;
};

struct ImageHashItem
{
	QString    file;
	QByteArray body;
	QString    hash;
	uint64_t   pHash { 0 };
	uint64_t   pHash2 { 0 };
	size_t     encodedSize { 0 };
	size_t     decodedSize { 0 };
	QSize      size;
	bool       linked { true };
	bool       hasAlpha { false };
};

using ImageHashItems = std::vector<ImageHashItem>;

struct BookHashItem
{
	QString         folder;
	QString         file;
	QByteArray      body;
	ImageHashItem   cover;
	ImageHashItems  images;
	HashParseResult parseResult;
};

class UTIL_EXPORT BookHashItemProvider
{
	NON_COPY_MOVABLE(BookHashItemProvider)

public:
	BookHashItemProvider(const QString& archivesFolder, QString folder);
	~BookHashItemProvider();

public:
	[[nodiscard]] QStringList  GetFiles() const;
	[[nodiscard]] BookHashItem Get(const QString& file) const;

private:
	struct Impl;
	PropagateConstPtr<Impl> m_impl;
};

UTIL_EXPORT std::ostream& operator<<(std::ostream& stream, const BookHashItem& bookHashItem);

class IBookHasher // NOLINT(cppcoreguidelines-special-member-functions)
{
public:
	virtual ~IBookHasher() = default;

	virtual BookHashItem GetHash(const QString& archivesFolder, QString folder, const QString& file) const = 0;
	virtual BookHashItem GetHash(DB::IDatabase& db, const QString& folder, const QString& file) const      = 0;
	virtual QByteArray   Serialize(const BookHashItem& bookHashItem) const                                 = 0;
	virtual BookHashItem Deserialize(const QByteArray& bytes) const                                        = 0;
	virtual QStringList  Compare(const BookHashItem& lhs, const BookHashItem& rhs) const                   = 0;
};

class AbstractBookHasher : public IBookHasher
{
};

UTIL_EXPORT std::unique_ptr<AbstractBookHasher> CreateBookHasher();

} // namespace HomeCompa::Util
