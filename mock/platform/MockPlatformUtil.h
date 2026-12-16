#pragma once

#include "platform/PlatformUtil.h"

namespace HomeCompa::Platform::Test {

class MockPlatformUtilProvider : public IPlatformUtilProvider
{
public: // IPlatformUtilProvider
	MOCK_METHOD(PlatformType, GetPlatformType, (), (const, noexcept, override));
	MOCK_METHOD(QString, GetPlatformName, (), (const, override));
	MOCK_METHOD(bool, IsRegisteredExtension, (const QString& extension), (const, override));
	MOCK_METHOD(void, SetKeyboardLayout, (const QString& locale), (const, override));
	MOCK_METHOD(void, SetKeyboardLayoutId, (const QString& id), (const, override));
	MOCK_METHOD(QString, GetKeyboardLayoutId, (), (const, override));
	MOCK_METHOD(bool, IsAppAddedToAutostart, (const QString& key), (const, override));
	MOCK_METHOD(void, AddToAutostart, (const QString& key, const QString& path, const QString& cmdLineArguments), (const, override));
	MOCK_METHOD(void, RemoveFromAutostart, (const QString& key), (const, override));
	MOCK_METHOD(QString, GetDefaultInstallerSuffix, (), (const, override));
};

static_assert(!std::is_abstract_v<MockPlatformUtilProvider>, "MockPlatformUtilProvider is abstract!");

}
