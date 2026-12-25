#pragma once

#include <gmock/gmock.h>

#include "util/app.h"

namespace HomeCompa::Util::Test {

class MockApplication : public IApplication
{
public:
	MOCK_METHOD(const InstallerDescription&, GetInstallerDescription, (), (const, override));
	MOCK_METHOD(QStringList, GetCommandLine, (), (const, override));
	MOCK_METHOD(QString, GetTemporaryDir, (), (const, override));
	MOCK_METHOD(QString, AppFilePath, (), (const, override));
	MOCK_METHOD(void, AppExit, (int code), (const, override));
};

static_assert(!std::is_abstract_v<MockApplication>, "MockApplication is abstract!");

}
