#pragma once

#include <memory>

#include <QStringList>

#include "export/util.h"

namespace HomeCompa::Util {

#define INSTALLER_MODE_ITEMS_X_MACRO                 \
	INSTALLER_MODE_ITEM(exe, "exe", true, false)     \
	INSTALLER_MODE_ITEM(wix, "msi", true, false)     \
	INSTALLER_MODE_ITEM(dmg, "dmg", true, false)     \
	INSTALLER_MODE_ITEM(portable, "7z", false, true) \
	INSTALLER_MODE_ITEM(deb, "deb", false, false)    \
	INSTALLER_MODE_ITEM(txz, "xz", false, true)

enum class InstallerType : uint8_t
{
#define INSTALLER_MODE_ITEM(NAME, _1, _2, _3) NAME,
	INSTALLER_MODE_ITEMS_X_MACRO
#undef INSTALLER_MODE_ITEM
};

struct InstallerDescription
{
	InstallerType type { InstallerType::exe };
	const char*   name { "exe" };
	const char*   ext { "exe" };
	bool          installable { true };
	bool          portable { false };
};

class IApplication // NOLINT(cppcoreguidelines-special-member-functions)
{
public:
	virtual ~IApplication()                                                           = default;
	[[nodiscard]] virtual const InstallerDescription& GetInstallerDescription() const = 0;
	[[nodiscard]] virtual QStringList                 GetCommandLine() const          = 0;
	[[nodiscard]] virtual QString                     GetTemporaryDir() const         = 0;
	[[nodiscard]] virtual QString                     AppFilePath() const             = 0;
	virtual void                                      AppExit(int code = 0) const     = 0;
};

class AbstractApplication : public IApplication
{
public:
	UTIL_EXPORT static std::unique_ptr<AbstractApplication> Create();
};

} // namespace HomeCompa::Util
