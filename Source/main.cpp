#include <QtWidgets/QApplication>

#include "LineCrafters.h"


int main(int argc, char * argv[])
{
  QApplication a(argc, argv);
  LineCrafters w;
  w.show();
  return a.exec();
}
