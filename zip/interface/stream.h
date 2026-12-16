#pragma once

class QIODevice;

namespace HomeCompa::ZipDetails {

class Stream
{
public:
	virtual ~Stream()              = default;
	virtual QIODevice& GetStream() = 0;
};

}
