#pragma once

namespace HomeCompa::ZipDetails {

class Stream;

class IFile
{
public:
	virtual ~IFile()                        = default;
	virtual std::unique_ptr<Stream> Read()  = 0;
	virtual std::unique_ptr<Stream> Write() = 0;
};

} // namespace HomeCompa::ZipDetails
