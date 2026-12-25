#include "app.h"

#include <QCoreApplication>
#include <QFile>
#include <QStandardPaths>
#include <QString>

#include "platform/PlatformUtil.h"

#include "log.h"

namespace HomeCompa::Util {

namespace {

constexpr InstallerDescription MODES[] {
#define INSTALLER_MODE_ITEM(NAME, EXT, INSTALLABLE, PORTABLE) { InstallerType::NAME, #NAME, EXT, INSTALLABLE, PORTABLE },
	INSTALLER_MODE_ITEMS_X_MACRO
#undef INSTALLER_MODE_ITEM
};

const InstallerDescription& GetDefaultInstallerDescription(const Platform::IPlatformUtilProvider& platformUtilProvider)
{
	const auto it = std::ranges::find(MODES, platformUtilProvider.GetDefaultInstallerSuffix(), [&](const auto& item) {
		return item.ext;
	});
	assert(it != std::end(MODES));
	PLOGD << "Installer mode: " << it->name;

	return *it;
}

class Application final : public AbstractApplication
{
public:
	const InstallerDescription& GetInstallerDescription() const override
	{
		Platform::PlatformUtilProvider platformUtilProvider;

		const auto fileNamePortable = QString("%1/installer_mode").arg(QCoreApplication::applicationDirPath());
		QFile      file(QString("%1/installer_mode").arg(QCoreApplication::applicationDirPath()));
		if (!file.open(QIODevice::ReadOnly))
			return GetDefaultInstallerDescription(platformUtilProvider);

		const auto bytes = QString::fromUtf8(file.readAll());
		PLOGD << "Installer mode: " << bytes;
		const auto it = std::ranges::find_if(MODES, [&](const auto& item) {
			return bytes.startsWith(item.name, Qt::CaseInsensitive);
		});
		return it != std::end(MODES) ? *it : GetDefaultInstallerDescription(platformUtilProvider);
	}

	QStringList GetCommandLine() const override
	{
		return QCoreApplication::arguments();
	}

	QString AppFilePath() const override
	{
		return QCoreApplication::applicationFilePath();
	}

	void AppExit(const int code) const override
	{
		return QCoreApplication::exit(code);
	}

	QString GetTemporaryDir() const override
	{
		return QStandardPaths::writableLocation(QStandardPaths::TempLocation);
	}
};

} // namespace

std::unique_ptr<AbstractApplication> AbstractApplication::Create()
{
	return std::make_unique<Application>();
}

} // namespace HomeCompa::Util
