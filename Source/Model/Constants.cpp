#include "Constants.h"

#include <cmath>

const double epsilon = 1e-4;

//-----------------------------------------------------------------------------
/**
  Функция эквивалентности.
*/
//---
bool IsEqual(double first, double second)
{
  return std::fabs(first - second) < epsilon;
}

//-----------------------------------------------------------------------------
/**
  Функция сравнения (строго меньше).
*/
//---
bool IsLess(double first, double second)
{
  return second - first > epsilon;
}

//-----------------------------------------------------------------------------
/**
  Функция сравнения (строго больше).
*/
//---
bool IsGreater(double first, double second)
{
  return !IsLess(first, second) && !IsEqual(first, second);
}
