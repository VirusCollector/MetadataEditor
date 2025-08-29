#include "MetadataEditor.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MetadataEditor w;
    w.show();
    if (argc == 2)
    {
        QString fp = QString(argv[1]);
        QFileInfo fi(fp);
        if (fi.isFile())
            w.HandleDroppedFile(fp);
    }
    return a.exec();
}
