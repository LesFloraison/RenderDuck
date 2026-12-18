#pragma once

#include <windows.h>

template <typename Char>
inline bool ShouldBlockStreamlinePluginLoad(const Char *path, DWORD flags, bool enabled, bool replay)
{
  if(!enabled || replay || !path ||
     (flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
               LOAD_LIBRARY_AS_IMAGE_RESOURCE)))
    return false;

  const Char *base = path;
  for(const Char *p = path; *p; ++p)
    if(*p == '/' || *p == '\\')
      base = p + 1;
  if(*base == '"')
    ++base;

  auto matches = [base](const char *name) {
    const Char *p = base;
    for(; *name; ++p, ++name)
    {
      Char c = (*p >= 'A' && *p <= 'Z') ? Char(*p + ('a' - 'A')) : *p;
      if(c != *name)
        return false;
    }
    return !*p || (*p == '"' && !p[1]);
  };

  return matches("sl.dlss_g") || matches("sl.dlss_g.dll") || matches("sl.latewarp") ||
         matches("sl.latewarp.dll");
}
