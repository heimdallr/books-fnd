#pragma once

#include <QString>

#include "export/platform.h"

class QRect;

namespace HomeCompa::Platform {

enum class PlatformType : uint8_t
{
	Windows,
	Linux,
	MacOS
};

class IPlatformUtilProvider // NOLINT(cppcoreguidelines-special-member-functions)
{
public:
	virtual ~IPlatformUtilProvider() = default;

public:
	virtual PlatformType GetPlatformType() const noexcept                                                                    = 0;
	virtual QString      GetPlatformName() const                                                                             = 0;
	virtual bool         IsRegisteredExtension(const QString& extension) const                                               = 0;
	virtual void         SetKeyboardLayout(const QString& locale) const                                                      = 0;
	virtual void         SetKeyboardLayoutId(const QString& id) const                                                        = 0;
	virtual QString      GetKeyboardLayoutId() const                                                                         = 0;
	virtual bool         IsAppAddedToAutostart(const QString& key) const                                                     = 0;
	virtual void         AddToAutostart(const QString& key, const QString& path, const QString& cmdLineArguments = {}) const = 0;
	virtual void         RemoveFromAutostart(const QString& key) const                                                       = 0;
	virtual QString      GetDefaultInstallerSuffix() const                                                                   = 0;
};

class PLATFORM_EXPORT PlatformUtilProvider final : public IPlatformUtilProvider
{
private: // IPlatformUtilProvider
	PlatformType GetPlatformType() const noexcept override;
	QString      GetPlatformName() const override;
	bool         IsRegisteredExtension(const QString& extension) const override;
	void         SetKeyboardLayout(const QString& locale) const override;
	void         SetKeyboardLayoutId(const QString& id) const override;
	QString      GetKeyboardLayoutId() const override;
	bool         IsAppAddedToAutostart(const QString& key) const override;
	void         AddToAutostart(const QString& key, const QString& path, const QString& cmdLineArguments) const override;
	void         RemoveFromAutostart(const QString& key) const override;
	QString      GetDefaultInstallerSuffix() const override;
};

} // namespace HomeCompa::Platform
