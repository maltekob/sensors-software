#ifndef intl_h
#define intl_h

#if defined(INTL_DE)
#include "intl_de.h"
#else
#warning No language defined, fallback to English
#include "intl_en.h"
#endif

#endif