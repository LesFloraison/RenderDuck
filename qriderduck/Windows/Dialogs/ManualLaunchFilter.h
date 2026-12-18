#pragma once

#include <QSet>
#include <QString>
#include <QStringList>

inline bool IsManualLaunchIgnoredProcess(const QString &name)
{
  static const QSet<QString> ignored = QSet<QString>::fromList(
      QStringLiteral(
          "qriderduck.exe|riderduckui.exe|riderduckcmd.exe|renderpro.exe|conhost.exe|"
          "nvngx_update.exe|nvcontainer.exe|nvdisplay.container.exe|nvidia share.exe|"
          "nvidia web helper.exe|epicwebhelper.exe|cefsubprocess.exe|unrealcefsubprocess.exe|"
          "crashreportclient.exe|crashpad_handler.exe|zfgamebrowser.exe|webengineprocess.exe|"
          "qtwebengineprocess.exe|msedgewebview2.exe|ace-service64.exe|ace-setup64.exe|"
          "ace-tray.exe|sguard64.exe|sguardsvc64.exe|easyanticheat.exe|easyanticheat_eos.exe|"
          "beservice.exe|bedaisy.exe|vgtray.exe|werfault.exe|werfaultsecure.exe|wermgr.exe|"
          "cmd.exe|powershell.exe|dllhost.exe|rundll32.exe")
          .split(QLatin1Char('|')));
  return ignored.contains(name.toLower());
}

inline bool IsManualLaunchIgnoredPath(const QString &normalisedPath)
{
  return normalisedPath.contains(QStringLiteral("/windows/system32/")) ||
         normalisedPath.contains(QStringLiteral("/windows/syswow64/"));
}

inline bool ShouldInjectManualLaunch(const QString &name, const QString &path, bool selected,
                                     bool hasSelected)
{
  return (selected || !hasSelected) && !IsManualLaunchIgnoredProcess(name) &&
         (selected || !IsManualLaunchIgnoredPath(path));
}
