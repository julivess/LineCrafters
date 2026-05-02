#pragma once

#include <QColor>
#include <QPen>

#include "../Model/Color.h"
#include "../Model/IFigure.h"

namespace view
{

/// Создание QPen на основе параметров внешнего вида фигуры.
QPen CreateQPenByFigure(const model::IFigure & figure);

} // namespace utils
