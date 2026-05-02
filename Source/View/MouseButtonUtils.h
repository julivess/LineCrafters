#pragma once

#include <Qt>

#include "UserMouseAction.h" 


/// Конвертирует из Qt::MouseButton в MouseButton.
MouseButton ConvertQtMouseButton(Qt::MouseButton qtButton);
