#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_MetadataEditor.h"
#include "AboutWidget.h"
#include "ole2.h"
#include "private/qzipreader_p.h"
#include "private/qzipwriter_p.h"
#include <QtXml/QDomDocument>
#include <Qstring>
#include <qregularexpression.h>
#include <QTimeZone>
#include <QFileDialog>
#include <QMessageBox>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <synchapi.h>
#include <QMimeData>
#include <QDragEnterEvent>
#include <QDropEvent>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef char c8;
typedef bool b8;
typedef wchar_t w8;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

class MetadataEditor : public QMainWindow
{
    Q_OBJECT

public:
    void Load();
    void LoadOld();
    void LoadNew();
    void Save();
    void SetLinesReadOnly(b8 state);
    void HandleDroppedFile(const QString& filePath);
    MetadataEditor(QWidget* parent = nullptr) : QMainWindow(parent){ui.setupUi(this); setAcceptDrops(true);}
    ~MetadataEditor() = default;  

protected:
    virtual void dragEnterEvent(QDragEnterEvent* event) override;
    virtual void dragMoveEvent(QDragMoveEvent* event) override;
    virtual void dropEvent(QDropEvent* event) override;

private slots:
    void SelectFileButtonClicked();
    void EditButtonClicked();
    void ExitEditButtonClicked();
    void SaveButtonClicked();
    void DeleteAllButtonClicked();
    void AboutButtonClicked();
    
private:
    Ui::MetadataEditorClass ui;
    u8 fileloaded = NONE;
    QString filepath;
    b8 editting = false;
    enum { NONE, DOC, XLS, PPT, DOCX, XLSX, PPTX };
};
