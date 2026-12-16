#include "PlatformUtil.h"

namespace HomeCompa::Platform {

PlatformType GetPlatformType() noexcept;
QString      GetPlatformName();
bool         IsRegisteredExtension(const QString& extension);
void         SetKeyboardLayout(const QString& locale);
void         SetKeyboardLayoutId(const QString& id);
QString      GetKeyboardLayoutId();
bool         IsAppAddedToAutostart(const QString& key);
void         AddToAutostart(const QString& key, const QString& path, const QString& cmdLineArguments = {});
void         RemoveFromAutostart(const QString& key);
QString      GetDefaultInstallerSuffix();

}

using namespace HomeCompa::Platform;

PlatformType PlatformUtilProvider::GetPlatformType() const noexcept
{
	return ::GetPlatformType();
}

QString PlatformUtilProvider::GetPlatformName() const
{
	return ::GetPlatformName();
}

bool PlatformUtilProvider::IsRegisteredExtension(const QString& extension) const
{
	return ::IsRegisteredExtension(extension);
}

void PlatformUtilProvider::SetKeyboardLayout(const QString& locale) const
{
	::SetKeyboardLayout(locale);
}

void PlatformUtilProvider::SetKeyboardLayoutId(const QString& id) const
{
	::SetKeyboardLayoutId(id);
}

QString PlatformUtilProvider::GetKeyboardLayoutId() const
{
	return ::GetKeyboardLayoutId();
}

bool PlatformUtilProvider::IsAppAddedToAutostart(const QString& key) const
{
	return ::IsAppAddedToAutostart(key);
}

void PlatformUtilProvider::AddToAutostart(const QString& key, const QString& path, const QString& cmdLineArguments) const
{
	::AddToAutostart(key, path, cmdLineArguments);
}

void PlatformUtilProvider::RemoveFromAutostart(const QString& key) const
{
	::RemoveFromAutostart(key);
}

QString PlatformUtilProvider::GetDefaultInstallerSuffix() const
{
	return ::GetDefaultInstallerSuffix();
}
