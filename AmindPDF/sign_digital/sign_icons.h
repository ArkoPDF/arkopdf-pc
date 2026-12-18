#pragma once

#include <gdiplus.h>
#include "sign_crypto.h"

namespace sigicons {






void DrawStatusIcon(Gdiplus::Graphics& g, const Gdiplus::RectF& rc, DigSigStatus status);

} 
