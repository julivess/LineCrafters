#pragma once

#include <string>

namespace model
{
class Picture;
}

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс сериализатора
/**
 Интерфейс ISerializator опрпеделяет базовые методы для чтения файла и записи в файл
*/
////////////////////////////////////////////////////////////////////////////////
class ISerializer
{
public:
  virtual bool Read(const std::string & path, model::Picture & picture) const = 0;
  virtual bool Write(const std::string & path, const model::Picture & picture) const = 0;
  virtual ~ISerializer() = default;
};
