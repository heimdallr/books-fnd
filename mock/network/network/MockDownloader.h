#pragma once

#include <gmock/gmock.h>

#include "network/network/downloader.h"

namespace HomeCompa::Network::Test {

class MockDownloader : public IDownloader
{
public: // IDownloader
	MOCK_METHOD(size_t, Download, (const QString& url, QIODevice& io, OnFinish callback, OnProgress progress, const Headers& headers), (override));
};

static_assert(!std::is_abstract_v<MockDownloader>, "MockDownloader is abstract!");

} // namespace HomeCompa::Network::Test
