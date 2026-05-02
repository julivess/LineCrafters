#include "JsonSerializator.h"

#include <QDebug>
#include <QStringConverter>

#include "JsonSerializatorVisitor.h"
#include "UtilitiesJson.h"

//------------------------------------------------------------------------------
/**
Прочитать список фигур из файла
\param path Путь к файлу
\param picture Класс, содержащий данные о фигурах на экране
\return индекатор об спешном чтении
*/
//---
bool JsonSerializator::Read(const std::string & path, model::Picture & picture) const
{
  QJsonDocument doc;
  QString file_path = QString::fromUtf8(path.data(), path.size());
  if (!LoadFromFile(doc, file_path))
  {
    assert(false && "Falied to load file");
    return false;
  }
  if (!doc.isArray())
  {
    assert(false && "Json root is not an array");
    return false;
  }
  const QJsonArray data = doc.array();
  for (const QJsonValue & value : data)
  {
    if (!value.isObject())
    {
      assert(false && "Invalid figure format");
      return false;
    }
    auto figure = DeserializeFigure(value.toObject());
    if (!figure)
    {
      assert(false && "Falied: null figure");
      return false;
    }
    picture.AddFigure(figure);
  }
  return true;
}

//------------------------------------------------------------------------------
/**
Записать фигуры из Picture в файл
\param path Путь к файлу
\param picture Класс, содержащий данные о фигурах на экране
\return индекатор об спешной записи в файл
*/
//---
bool JsonSerializator::Write(const std::string & path, const model::Picture & picture) const
{
  QJsonArray scene;
  for (const auto & figure : picture.GetFigures())
  {
    QJsonObject obj_figure = SerializerFigure(figure);
    if (obj_figure.isEmpty())
    {
      assert(false && "Falied: JSON object is empty");
      return false;
    }
    scene.append(SerializerFigure(figure));
  }
  return SaveToFile(QJsonDocument(scene), QString::fromUtf8(path));
}

//------------------------------------------------------------------------------
/**
Загрузка json объектов из файла
\param path Путь к файлу
\param picture Класс, содержащий данные о фигурах на экране
\return индекатор об спешной загрузке
*/
//---
bool JsonSerializator::LoadFromFile(QJsonDocument & doc, const QString & file_path) const
{
  // проверка существования файла
  QFileInfo file_info(file_path);
  if (!file_info.exists())
  {
    assert(false && "error: File does not exist");
    return false;
  }

  // проверка файла на пустоту
  if (file_info.size() == 0)
  {
    assert(false && "warning: File is empty");
    return false;
  }

  QFile file(file_path);
  if (!file.open(QIODevice::ReadOnly))
  {
    assert(false && "error: Failed to open file");
    return false;
  }

  QByteArray data = file.readAll();
  if (data.isEmpty())
  {
    assert(false && "error: No data read from file");
    return false;
  }

  QJsonParseError parse_error;
  doc = QJsonDocument::fromJson(data, &parse_error);

  if (parse_error.error != QJsonParseError::NoError)
  {
    assert(false && "error: json parse error at offset");
    return false;
  }

  if (doc.isNull() || (doc.isEmpty() && !doc.isArray()))
  {
    assert(false && "error: Invalid json structure in file");
    return false;
  }

  return true;
}

//------------------------------------------------------------------------------
/**
Сохранение json объектов в файл
\param path Путь к файлу
\param picture Класс, содержащий данные о фигурах на экране
\return индекатор об спешном сохранении
*/
//---
bool JsonSerializator::SaveToFile(const QJsonDocument & doc, const QString & file_path) const
{
  // Создание директории
  const QString abs_path = QFileInfo(file_path).absolutePath();
  if (!QDir().mkpath(abs_path))
  {
    assert(false && "Falied to create directory");
    return false;
  }

  // Инициализация QSaveFile
  QSaveFile file(file_path);
  if (!file.open(QIODevice::WriteOnly))
  {
    assert(false && "Falied to open file for writing");
    return false;
  }

  // Запись данных
  const QByteArray data = doc.toJson(QJsonDocument::Indented);
  const qint64 bytes_written = file.write(data);

  if (bytes_written != data.size())
  {
    assert(false && "Falied write");
    file.cancelWriting();
    return false;
  }

  // Проверка, что файл сохранился, переименование временного файла при успешном сохранении, удаление временного файла при неудаче
  if (!file.commit())
  {
    assert(false && "Falied to commit changes to file");
    return false;
  }
  return true;
}


//------------------------------------------------------------------------------
/**
Сериализация объекта фигуры в JSON-представлении
определяет тип фигуры и выболняет преобразование в json объект
\param figure указатель на фигуру
\return json объект, содержащий сериализованные данные фигуры
*/
//---
QJsonObject JsonSerializator::SerializerFigure(const std::shared_ptr<model::IFigure> figure) const
{
  if (!figure)
  {
    assert(false && "Null figure");
    return QJsonObject();
  }
  JsonSerializerVisitor visitor;
  figure->Accept(visitor);
  return visitor.GetResult();
}

//------------------------------------------------------------------------------
/**
Дессериализация объекта фигуры из JSON-представления
\param j json объект для дессириализации
\return фигура, полученная из обьекта
*/
//---
std::shared_ptr<model::IFigure> JsonSerializator::DeserializeFigure(const QJsonObject & obj) const
{
  if (!obj.contains(serializer::c_typeFigure))
    assert(false && "Falied type missing");
  const QString type_string = obj[serializer::c_typeFigure].toString();
  if (auto type = serializer::StringToType(type_string))
  {
    switch (type.value())
    {
      case model::FigureType::Dot:
        return DotFromJson(obj);
      case model::FigureType::Line:
        return LineFromJson(obj);
      case model::FigureType::Rectangle:
        return RectangleFromJson(obj);
      case model::FigureType::BrokenLine:
        return BrokenLineFromJson(obj);
    }
  }
  return nullptr;
}
