#pragma once

#include <functional>

#include <QHash>
#include <QString>

#include "fnd/memory.h"

#include "headers.h"

#include "export/network.h"

class QHttpHeaders;
class QIODevice;
class QString;

namespace HomeCompa::Network {

class IDownloader // NOLINT(cppcoreguidelines-special-member-functions)
{
public:
	using OnFinish   = std::function<void(size_t id, int code, const QString& message)>;
	using OnProgress = std::function<void(int64_t bytesReceived, int64_t bytesTotal, bool& stopped)>;

public:
	virtual ~IDownloader()                                                                                                               = default;
	virtual size_t Download(const QString& url, QIODevice& io, OnFinish callback, OnProgress progress = {}, const Headers& headers = {}) = 0;
};

class AbstractDownloader : public IDownloader
{
public:
	NETWORK_EXPORT static std::unique_ptr<AbstractDownloader> Create();
};

} // namespace HomeCompa::Network
