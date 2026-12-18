// Build twice: /LD /DMOCK_INTERPOSER /Fe:sl.interposer.dll, then as EXE with QtCore.
#include <stdint.h>
#include <windows.h>

#ifdef MOCK_INTERPOSER
#define EXPORT extern "C" __declspec(dllexport) uint32_t __cdecl
EXPORT slIsFeatureSupported(uint32_t f, const void *) { return 100 + f; }
EXPORT slIsFeatureLoaded(uint32_t f, bool *l) { *l = true; return 200 + f; }
EXPORT slSetFeatureLoaded(uint32_t f, bool l) { return (l ? 300 : 400) + f; }
EXPORT slGetFeatureRequirements(uint32_t f, void *) { return 500 + f; }
EXPORT slGetNativeInterface(void *, void **) { return 600; }
#else
#include <cstdio>
#include "qriderduck/Windows/Dialogs/ManualLaunchFilter.h"
#include "riderduck/os/win32/streamline_loader.h"

#define CHECK(expr)                                      \
  do                                                     \
  {                                                      \
    if(!(expr))                                          \
    {                                                    \
      printf("Failed line %d: %s\n", __LINE__, #expr);   \
      return 1;                                          \
    }                                                    \
  } while(0)

struct Features
{
  uint32_t(__cdecl *supported)(uint32_t, const void *);
  uint32_t(__cdecl *loaded)(uint32_t, bool *);
  uint32_t(__cdecl *set)(uint32_t, bool);
  uint32_t(__cdecl *reqs)(uint32_t, void *);

  explicit Features(HMODULE m)
      : supported((decltype(supported))GetProcAddress(m, "slIsFeatureSupported")),
        loaded((decltype(loaded))GetProcAddress(m, "slIsFeatureLoaded")),
        set((decltype(set))GetProcAddress(m, "slSetFeatureLoaded")),
        reqs((decltype(reqs))GetProcAddress(m, "slGetFeatureRequirements"))
  {
  }
};

int main()
{
  for(auto n : {"nvngx_update.exe", "EpicWebHelper.exe", "ACE-Service64.exe", "cmd.exe"})
    CHECK(!ShouldInjectManualLaunch(n, "", false, false));
  CHECK(!ShouldInjectManualLaunch("NVContainer.exe", "", true, true));

  for(auto p : {"c:/windows/system32/driverstore/a.exe", "c:/windows/system32/b.exe",
                "c:/windows/syswow64/c.exe"})
  {
    CHECK(!ShouldInjectManualLaunch("helper.exe", p, false, false));
    CHECK(ShouldInjectManualLaunch("helper.exe", p, true, true));
  }
  CHECK(ShouldInjectManualLaunch("Game.exe", "d:/game/game.exe", true, true));
  CHECK(!ShouldInjectManualLaunch("Game.exe", "d:/game/game.exe", false, true));
  CHECK(ShouldInjectManualLaunch("Game.exe", "d:/game/game.exe", false, false));

  CHECK(ShouldBlockStreamlinePluginLoad("\"D:\\Games\\SL.DLSS_G.DLL\"", 0, true, false));
  CHECK(ShouldBlockStreamlinePluginLoad(L"D:/Games/sl.LateWarp.dll", 0, true, false));
  CHECK(ShouldBlockStreamlinePluginLoad("sl.dlss_g", 0, true, false));
  CHECK(ShouldBlockStreamlinePluginLoad(L"sl.latewarp", 0, true, false));
  for(auto f : {LOAD_LIBRARY_AS_DATAFILE, LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE,
                LOAD_LIBRARY_AS_IMAGE_RESOURCE})
    CHECK(!ShouldBlockStreamlinePluginLoad("sl.dlss_g.dll", f, true, false));
  for(auto n : {"sl.interposer.dll", "sl.common.dll", "sl.reflex.dll", "sl.pcl.dll",
                "sl.deepdvc.dll", "d3d12.dll", "sl.dlss.dll", "sl.dlss_g.dll.bak"})
    CHECK(!ShouldBlockStreamlinePluginLoad(n, 0, true, false));
  CHECK(!ShouldBlockStreamlinePluginLoad("sl.dlss_g.dll", 0, false, false));
  CHECK(!ShouldBlockStreamlinePluginLoad("sl.dlss_g.dll", 0, true, true));
  CHECK(!ShouldBlockStreamlinePluginLoad((const char *)NULL, 0, true, false));

  HMODULE plugin = LoadLibraryW(L"sl.dlss_g.dll");
  HMODULE sl = LoadLibraryW(L"sl.interposer.dll");
  CHECK(plugin && FreeLibrary(plugin) && sl);

  Features cached(sl);
  CHECK(cached.supported && cached.supported(1000, NULL) == 1100);
  CHECK(LoadLibraryW(L"riderduck.dll"));
  CHECK(!LoadLibraryW(L"sl.dlss_g.dll") && GetLastError() == ERROR_MOD_NOT_FOUND);
  CHECK(!LoadLibraryA("sl.dlss_g.dll") && GetLastError() == ERROR_MOD_NOT_FOUND);
  CHECK(LoadLibraryExW(L"sl.dlss_g.dll", NULL, LOAD_LIBRARY_AS_DATAFILE));

  for(auto api : {cached, Features(sl)})
  {
    bool loaded = true;
    CHECK(api.supported && api.loaded && api.set && api.reqs);
    CHECK(api.supported(1000, NULL) == 31);
    CHECK(api.loaded(1000, &loaded) == 0 && !loaded);
    CHECK(api.loaded(1000, NULL) == 0);
    CHECK(api.set(1000, true) == 31 && api.set(1000, false) == 1400);
    CHECK(api.reqs(1000, NULL) == 31);
    for(uint32_t id : {0U, 3U})
    {
      loaded = false;
      CHECK(api.supported(id, NULL) == 100 + id);
      CHECK(api.loaded(id, &loaded) == 200 + id && loaded);
      CHECK(api.set(id, true) == 300 + id && api.set(id, false) == 400 + id);
      CHECK(api.reqs(id, NULL) == 500 + id);
    }
  }

  auto native = (uint32_t(__cdecl *)(void *, void **))GetProcAddress(sl, "slGetNativeInterface");
  CHECK(native && native(NULL, NULL) == 600);
  puts("PASS all streamline compat checks");
  return 0;
}
#endif
