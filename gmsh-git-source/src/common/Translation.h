// Translation of the interface strings (see Translation.cpp).
#ifndef GMSH_TRANSLATION_H
#define GMSH_TRANSLATION_H

// Returns the localized version of msg, or msg itself when no translation is
// available or when the interface language is not set to Chinese (GMSH_LANG).
const char *tr(const char *msg);

#endif
