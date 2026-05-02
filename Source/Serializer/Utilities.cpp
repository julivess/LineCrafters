#include "Utilities.h"

//------------------------------------------------------------------------------
/**
Возвращает тип фугуры по строке 
\param str строка с названием типа
*/
//---
std::optional<model::FigureType> serializer::StringToType(const QString & str)
{
  static const std::map<QString, model::FigureType> c_type = {{c_typeDot, model::FigureType::Dot},
                                                              {c_typeLine, model::FigureType::Line},
                                                              {c_typeRect, model::FigureType::Rectangle},
                                                              {c_typeBroken, model::FigureType::BrokenLine}};

  auto it = c_type.find(str);
  if (it != c_type.end())
    return it->second;
  assert(false && "Invalid type");
  return std::nullopt;
}

//------------------------------------------------------------------------------
/**
Возвращает тип фугуры по строке 
\param type тип фигуры
*/
//---
std::optional<QString> serializer::TypeToString(const model::FigureType& type)
{
  static const std::map<model::FigureType, QString> c_type = {{model::FigureType::Dot, c_typeDot},
                                                              {model::FigureType::Line, c_typeLine},
                                                              {model::FigureType::Rectangle, c_typeRect},
                                                              {model::FigureType::BrokenLine, c_typeBroken}};
  auto it = c_type.find(type);
  if (it != c_type.end())
    return it->second;
  assert(false && "Invalid type");
  return std::nullopt;
}