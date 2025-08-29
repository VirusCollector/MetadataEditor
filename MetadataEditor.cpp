#include "utils.h"

#define zhno "\xb7\xf1\x00\x75"
#define c8tzh(p) QString::fromLocal8Bit(p)
#define w8tzh(p) QString::fromWCharArray(p)
#define title c8tzh("Office元数据编辑器")
#define GetStr(p) ((p.vt == VT_LPSTR)? c8tzh(p.pszVal) : w8tzh(p.pwszVal))

static const FMTID fmtidSummaryInfo = { 0xF29F85E0, 0x4FF9, 0x1068, {0xAB, 0x91, 0x08, 0x00, 0x2B, 0x27, 0xB3, 0xD9} }; // FMTID_SummaryInformation
static const FMTID fmtidDocSummaryInfo = { 0xD5CDD502, 0x2E9C, 0x101B, {0x93, 0x97, 0x08, 0x00, 0x2B, 0x2C, 0xF9, 0xAE} }; // FMTID_DocSummaryInformation

static PROPSPEC sipropspec[] = 
{
    { PRSPEC_PROPID, PIDSI_TITLE },                         
    { PRSPEC_PROPID, PIDSI_SUBJECT },                 
    { PRSPEC_PROPID, PIDSI_AUTHOR },                    
    { PRSPEC_PROPID, PIDSI_KEYWORDS },             
    { PRSPEC_PROPID, PIDSI_COMMENTS },    
    { PRSPEC_PROPID, PIDSI_TEMPLATE},
    { PRSPEC_PROPID, PIDSI_LASTAUTHOR },           
    { PRSPEC_PROPID, PIDSI_REVNUMBER },            
    { PRSPEC_PROPID, PIDSI_EDITTIME },       
    { PRSPEC_PROPID, PIDSI_LASTPRINTED},
    { PRSPEC_PROPID, PIDSI_CREATE_DTM},
    { PRSPEC_PROPID, PIDSI_LASTSAVE_DTM},
    { PRSPEC_PROPID, PIDSI_PAGECOUNT },             
    { PRSPEC_PROPID, PIDSI_WORDCOUNT },     
    { PRSPEC_PROPID, PIDSI_CHARCOUNT },
    { PRSPEC_PROPID, PIDSI_THUMBNAIL},
    { PRSPEC_PROPID, PIDSI_APPNAME},
    { PRSPEC_PROPID, PIDSI_DOC_SECURITY}
};

static PROPSPEC dsipropspec[] = 
{
    { PRSPEC_PROPID, PIDDSI_CATEGORY },    
    { PRSPEC_PROPID, PIDDSI_PRESFORMAT },
    { PRSPEC_PROPID, PIDDSI_BYTECOUNT },
    { PRSPEC_PROPID, PIDDSI_LINECOUNT },
    { PRSPEC_PROPID, PIDDSI_PARCOUNT },
    { PRSPEC_PROPID, PIDDSI_SLIDECOUNT },
    { PRSPEC_PROPID, PIDDSI_NOTECOUNT },
    { PRSPEC_PROPID, PIDDSI_HIDDENCOUNT },
    { PRSPEC_PROPID, PIDDSI_MMCLIPCOUNT },
    { PRSPEC_PROPID, PIDDSI_SCALE },
    { PRSPEC_PROPID, PIDDSI_HEADINGPAIR },
    { PRSPEC_PROPID, PIDDSI_DOCPARTS },
    { PRSPEC_PROPID, PIDDSI_MANAGER },
    { PRSPEC_PROPID, PIDDSI_COMPANY },
    { PRSPEC_PROPID, PIDDSI_LINKSDIRTY }
};

static PROPVARIANT sipropvar[ARRAYSIZE(sipropspec)] = { 0 };
static PROPVARIANT dsipropvar[ARRAYSIZE(dsipropspec)] = { 0 };
static QDomDocument CoreXml, AppXml;
static QDomElement CoreRoot, AppRoot;


void MetadataEditor::LoadOld()
{
    IStorage* pStorage = NULL;
    IPropertySetStorage* pPropSetStg = NULL;
    IPropertyStorage* pPropStg = NULL;
    HRESULT hr = S_OK;
    const w8* name = reinterpret_cast<const w8*>(filepath.utf16());
    if (FAILED(hr = StgOpenStorage(name, NULL, STGM_DIRECT | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, NULL, 0, &pStorage)))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该复合文件！"));
        goto Cleanup;
    }
    if (FAILED(hr = pStorage->QueryInterface(IID_IPropertySetStorage, (void**)&pPropSetStg)))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法请求接口！"));
        goto Cleanup;
    }
    if (FAILED(hr = pPropSetStg->Open(fmtidSummaryInfo, STGM_READ | STGM_SHARE_EXCLUSIVE, &pPropStg)))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该复合文件摘要信息属性集！"));
        goto Cleanup;
    }
    if (FAILED(hr = pPropStg->ReadMultiple(ARRAYSIZE(sipropspec), sipropspec, sipropvar)))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法读取该复合文件摘要信息属性集！"));
        goto Cleanup;
    }
    if (FAILED(pPropSetStg->Open(fmtidDocSummaryInfo, STGM_READ | STGM_SHARE_EXCLUSIVE, &pPropStg)))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该复合文件文档摘要信息属性集！"));
        goto Cleanup;
    }
    if (FAILED(hr = pPropStg->ReadMultiple(ARRAYSIZE(dsipropspec), dsipropspec, dsipropvar)))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法读取该复合文件文档摘要信息属性集！"));
        goto Cleanup;
    }

    if (filepath.right(3) == "doc")
    {
        ui.TitleEdit->setText(GetStr(sipropvar[PIDSI_TITLE - 2]));
        ui.SubjectEdit->setText(GetStr(sipropvar[PIDSI_SUBJECT - 2]));
        ui.KeywordsEdit->setText(GetStr(sipropvar[PIDSI_KEYWORDS - 2]));
        ui.CategoryEdit->setText(GetStr(dsipropvar[PIDDSI_CATEGORY - 2]));
        ui.CommentsEdit->setText(GetStr(sipropvar[PIDSI_COMMENTS - 2]));

        ui.AuthorEdit->setText(GetStr(sipropvar[PIDSI_AUTHOR - 2]));
        ui.LastAuthorEdit->setText(GetStr(sipropvar[PIDSI_LASTAUTHOR - 2]));
        ui.RevnumberEdit->setText(GetStr(sipropvar[PIDSI_REVNUMBER - 2]));
        ui.AppnameEdit->setText(GetStr(sipropvar[PIDSI_APPNAME - 2]));
        ui.CompanyEdit->setText(GetStr(dsipropvar[PIDDSI_COMPANY - 2]));
        ui.ManagerEdit->setText(GetStr(dsipropvar[PIDDSI_MANAGER - 2]));
        ui.CreateDTMEdit->setText(FILETIMEToQString(sipropvar[PIDSI_CREATE_DTM - 2].filetime));
        ui.LastsaveDTMEdit->setText(FILETIMEToQString(sipropvar[PIDSI_LASTSAVE_DTM - 2].filetime));
        ui.LastprintedEdit->setText(FILETIMEToQString(sipropvar[PIDSI_LASTPRINTED - 2].filetime));
        ui.EdittimeEdit->setText(FILETIMEToQString(sipropvar[PIDSI_EDITTIME - 2].filetime, true));

        ui.PageCountEdit->setText(QString::number(dsipropvar[PIDDSI_PARCOUNT - 2].intVal));
        ui.WordcountEdit->setText(QString::number(sipropvar[PIDSI_WORDCOUNT - 2].intVal));
        ui.CharcountEdit->setText(QString::number(sipropvar[PIDSI_CHARCOUNT - 2].intVal));
        ui.LinecountEdit->setText(QString::number(dsipropvar[PIDDSI_LINECOUNT - 2].intVal));
        ui.ParcountEdit->setText(QString::number(dsipropvar[PIDDSI_PARCOUNT - 2].intVal));
        ui.SlidecountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.NotecountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.HiddencountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.MmclipcountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.PresformatEdit->setText(c8tzh("Word不具有该属性！"));
        ui.TemplateEdit->setText(GetStr(sipropvar[PIDSI_TEMPLATE - 2]));
        ui.ScaleEdit->setText(c8tzh(dsipropvar[PIDDSI_SCALE - 2].boolVal ? "是" : zhno));
        ui.LinksdirtyEdit->setText(c8tzh(dsipropvar[PIDDSI_LINKSDIRTY - 2].boolVal ? "是" : zhno));
        fileloaded = DOC;
    }
    else if (filepath.right(3) == "xls")
    {
        ui.TitleEdit->setText(GetStr(sipropvar[PIDSI_TITLE - 2]));
        ui.SubjectEdit->setText(GetStr(sipropvar[PIDSI_SUBJECT - 2]));
        ui.KeywordsEdit->setText(GetStr(sipropvar[PIDSI_KEYWORDS - 2]));
        ui.CategoryEdit->setText(GetStr(dsipropvar[PIDDSI_CATEGORY - 2]));
        ui.CommentsEdit->setText(GetStr(sipropvar[PIDSI_COMMENTS - 2]));

        ui.AuthorEdit->setText(GetStr(sipropvar[PIDSI_AUTHOR - 2]));
        ui.LastAuthorEdit->setText(GetStr(sipropvar[PIDSI_LASTAUTHOR - 2]));
        ui.RevnumberEdit->setText(GetStr(sipropvar[PIDSI_REVNUMBER - 2]));
        ui.AppnameEdit->setText(GetStr(sipropvar[PIDSI_APPNAME - 2]));
        ui.CompanyEdit->setText(GetStr(dsipropvar[PIDDSI_COMPANY - 2]));
        ui.ManagerEdit->setText(GetStr(dsipropvar[PIDDSI_MANAGER - 2]));
        ui.CreateDTMEdit->setText(FILETIMEToQString(sipropvar[PIDSI_CREATE_DTM - 2].filetime));
        ui.LastsaveDTMEdit->setText(FILETIMEToQString(sipropvar[PIDSI_LASTSAVE_DTM - 2].filetime));
        ui.LastprintedEdit->setText(FILETIMEToQString(sipropvar[PIDSI_LASTPRINTED - 2].filetime));
        ui.EdittimeEdit->setText(c8tzh("Excel不具有该属性！"));

        ui.PageCountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.WordcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.CharcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.LinecountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.ParcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.SlidecountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.NotecountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.HiddencountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.MmclipcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.PresformatEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.TemplateEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.ScaleEdit->setText(c8tzh(dsipropvar[PIDDSI_SCALE - 2].boolVal ? "是" : zhno));
        ui.LinksdirtyEdit->setText(c8tzh(dsipropvar[PIDDSI_LINKSDIRTY - 2].boolVal ? "是" : zhno));
        fileloaded = XLS;
    }
    else if (filepath.right(3) == "ppt")
    {
        ui.TitleEdit->setText(GetStr(sipropvar[PIDSI_TITLE - 2]));
        ui.SubjectEdit->setText(GetStr(sipropvar[PIDSI_SUBJECT - 2]));
        ui.KeywordsEdit->setText(GetStr(sipropvar[PIDSI_KEYWORDS - 2]));
        ui.CategoryEdit->setText(GetStr(dsipropvar[PIDDSI_CATEGORY - 2]));
        ui.CommentsEdit->setText(GetStr(sipropvar[PIDSI_COMMENTS - 2]));

        ui.AuthorEdit->setText(GetStr(sipropvar[PIDSI_AUTHOR - 2]));
        ui.LastAuthorEdit->setText(GetStr(sipropvar[PIDSI_LASTAUTHOR - 2]));
        ui.RevnumberEdit->setText(GetStr(sipropvar[PIDSI_REVNUMBER - 2]));
        ui.AppnameEdit->setText(GetStr(sipropvar[PIDSI_APPNAME - 2]));
        ui.CompanyEdit->setText(GetStr(dsipropvar[PIDDSI_COMPANY - 2]));
        ui.ManagerEdit->setText(GetStr(dsipropvar[PIDDSI_MANAGER - 2]));
        ui.CreateDTMEdit->setText(FILETIMEToQString(sipropvar[PIDSI_CREATE_DTM - 2].filetime));
        ui.LastsaveDTMEdit->setText(FILETIMEToQString(sipropvar[PIDSI_LASTSAVE_DTM - 2].filetime));
        ui.LastprintedEdit->setText(FILETIMEToQString(sipropvar[PIDSI_LASTPRINTED - 2].filetime));
        ui.EdittimeEdit->setText(FILETIMEToQString(sipropvar[PIDSI_EDITTIME - 2].filetime, true));

        ui.PageCountEdit->setText(c8tzh("PowerPoint不具有该属性！"));
        ui.WordcountEdit->setText(QString::number(sipropvar[PIDSI_WORDCOUNT - 2].intVal));
        ui.CharcountEdit->setText(c8tzh("PowerPoint不具有该属性！"));
        ui.LinecountEdit->setText(QString::number(dsipropvar[PIDDSI_LINECOUNT - 2].intVal));
        ui.ParcountEdit->setText(QString::number(dsipropvar[PIDDSI_PARCOUNT - 2].intVal));
        ui.SlidecountEdit->setText(QString::number(dsipropvar[PIDDSI_SLIDECOUNT - 2].intVal));
        ui.NotecountEdit->setText(QString::number(dsipropvar[PIDDSI_NOTECOUNT - 2].intVal));
        ui.HiddencountEdit->setText(QString::number(dsipropvar[PIDDSI_HIDDENCOUNT - 2].intVal));
        ui.MmclipcountEdit->setText(QString::number(dsipropvar[PIDDSI_MMCLIPCOUNT - 2].intVal));
        ui.PresformatEdit->setText(GetStr(dsipropvar[PIDDSI_PRESFORMAT - 2]));
        ui.TemplateEdit->setText(GetStr(sipropvar[PIDSI_TEMPLATE - 2]));
        ui.ScaleEdit->setText(c8tzh(dsipropvar[PIDDSI_SCALE - 2].boolVal ? "是" : zhno));
        ui.LinksdirtyEdit->setText(c8tzh(dsipropvar[PIDDSI_LINKSDIRTY - 2].boolVal ? "是" : zhno));
        fileloaded = PPT;
    }
    else
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("该拓展名暂不支持！"));
        goto Cleanup;
    }

Cleanup:
    if (pPropStg)
        pPropStg->Release();
    if (pPropSetStg)
        pPropSetStg->Release();
    if (pStorage)
        pStorage->Release();
    return;
}

void MetadataEditor::LoadNew()
{
    QZipReader zip(filepath);
    if (!zip.exists())
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该文件！"));
        return;
    }

    QByteArray Core = zip.fileData("docProps/core.xml");
    QByteArray App = zip.fileData("docProps/app.xml");
    if (Core.isEmpty())
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开core.xml文件！"));
        zip.close();
        return;
    }
    if (App.isEmpty())
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开app.xml文件！"));
        zip.close();
        return;
    }

    if (!CoreXml.setContent(Core))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法读取core.xml文件！"));
        zip.close();
        return;
    }
    if (!AppXml.setContent(App))
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法读取app.xml文件！"));
        zip.close();
        return;
    }

    CoreRoot = CoreXml.documentElement();
    AppRoot = AppXml.documentElement();

    if (filepath.right(4) == "docx")
    {
        ui.TitleEdit->setText(CoreRoot.firstChildElement("dc:title").text());
        ui.SubjectEdit->setText(CoreRoot.firstChildElement("dc:subject").text());
        ui.KeywordsEdit->setText(CoreRoot.firstChildElement("cp:keywords").text());
        ui.CategoryEdit->setText(CoreRoot.firstChildElement("cp:category").text());
        ui.CommentsEdit->setText(CoreRoot.firstChildElement("dc:description").text());

        ui.AuthorEdit->setText(CoreRoot.firstChildElement("dc:creator").text());
        ui.LastAuthorEdit->setText(CoreRoot.firstChildElement("cp:lastModifiedBy").text());
        ui.RevnumberEdit->setText(CoreRoot.firstChildElement("cp:revision").text());
        ui.VersionEdit->setText(CoreRoot.firstChildElement("cp:version").text());
        ui.AppnameEdit->setText(AppRoot.firstChildElement("Application").text());
        ui.CompanyEdit->setText(AppRoot.firstChildElement("Company").text());
        ui.ManagerEdit->setText(AppRoot.firstChildElement("Manager").text());
        ui.CreateDTMEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("dcterms:created").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.LastsaveDTMEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("dcterms:modified").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.LastprintedEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("cp:lastPrinted").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.EdittimeEdit->setText(QDateTime::fromSecsSinceEpoch(AppRoot.firstChildElement("TotalTime").text().toLongLong() * 60 - 28800).toString("hh:mm:ss"));

        ui.PageCountEdit->setText(AppRoot.firstChildElement("Pages").text());
        ui.WordcountEdit->setText(AppRoot.firstChildElement("Words").text());
        ui.CharcountEdit->setText(AppRoot.firstChildElement("Characters").text());
        ui.LinecountEdit->setText(AppRoot.firstChildElement("Lines").text());
        ui.ParcountEdit->setText(AppRoot.firstChildElement("Paragraphs").text());
        ui.SlidecountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.NotecountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.HiddencountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.MmclipcountEdit->setText(c8tzh("Word不具有该属性！"));
        ui.PresformatEdit->setText(c8tzh("Word不具有该属性！"));
        ui.TemplateEdit->setText(AppRoot.firstChildElement("Template").text());
        ui.ScaleEdit->setText(c8tzh((AppRoot.firstChildElement("ScaleCrop").text() == "true") ? "是" : zhno));
        ui.LinksdirtyEdit->setText(c8tzh((AppRoot.firstChildElement("HyperlinksChanged").text() == "true") ? "是" : zhno));
        fileloaded = DOCX;
    }
    else if (filepath.right(4) == "xlsx")
    {
        ui.TitleEdit->setText(CoreRoot.firstChildElement("dc:title").text());
        ui.SubjectEdit->setText(CoreRoot.firstChildElement("dc:subject").text());
        ui.KeywordsEdit->setText(CoreRoot.firstChildElement("cp:keywords").text());
        ui.CategoryEdit->setText(CoreRoot.firstChildElement("cp:category").text());
        ui.CommentsEdit->setText(CoreRoot.firstChildElement("dc:description").text());

        ui.AuthorEdit->setText(CoreRoot.firstChildElement("dc:creator").text());
        ui.LastAuthorEdit->setText(CoreRoot.firstChildElement("cp:lastModifiedBy").text());
        ui.RevnumberEdit->setText(CoreRoot.firstChildElement("cp:revision").text());
        ui.VersionEdit->setText(CoreRoot.firstChildElement("cp:version").text());
        ui.AppnameEdit->setText(AppRoot.firstChildElement("Application").text());
        ui.CompanyEdit->setText(AppRoot.firstChildElement("Company").text());
        ui.ManagerEdit->setText(AppRoot.firstChildElement("Manager").text());
        ui.CreateDTMEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("dcterms:created").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.LastsaveDTMEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("dcterms:modified").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.LastprintedEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("cp:lastPrinted").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.EdittimeEdit->setText(QDateTime::fromSecsSinceEpoch(AppRoot.firstChildElement("TotalTime").text().toLongLong() * 60 - 28800).toString("hh:mm:ss"));
    
        ui.PageCountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.WordcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.CharcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.LinecountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.ParcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.SlidecountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.NotecountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.HiddencountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.MmclipcountEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.PresformatEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.TemplateEdit->setText(c8tzh("Excel不具有该属性！"));
        ui.ScaleEdit->setText(c8tzh((AppRoot.firstChildElement("ScaleCrop").text() == "true") ? "是" : zhno));
        ui.LinksdirtyEdit->setText(c8tzh((AppRoot.firstChildElement("HyperlinksChanged").text() == "true") ? "是" : zhno));
        fileloaded = XLSX;
    }
    else if (filepath.right(4) == "pptx")
    {
        ui.TitleEdit->setText(CoreRoot.firstChildElement("dc:title").text());
        ui.SubjectEdit->setText(CoreRoot.firstChildElement("dc:subject").text());
        ui.KeywordsEdit->setText(CoreRoot.firstChildElement("cp:keywords").text());
        ui.CategoryEdit->setText(CoreRoot.firstChildElement("cp:category").text());
        ui.CommentsEdit->setText(CoreRoot.firstChildElement("dc:description").text());

        ui.AuthorEdit->setText(CoreRoot.firstChildElement("dc:creator").text());
        ui.LastAuthorEdit->setText(CoreRoot.firstChildElement("cp:lastModifiedBy").text());
        ui.RevnumberEdit->setText(CoreRoot.firstChildElement("cp:revision").text());
        ui.VersionEdit->setText(CoreRoot.firstChildElement("cp:version").text());
        ui.AppnameEdit->setText(AppRoot.firstChildElement("Application").text());
        ui.CompanyEdit->setText(AppRoot.firstChildElement("Company").text());
        ui.ManagerEdit->setText(AppRoot.firstChildElement("Manager").text());
        ui.CreateDTMEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("dcterms:created").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.LastsaveDTMEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("dcterms:modified").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.LastprintedEdit->setText(QDateTime::fromString(CoreRoot.firstChildElement("cp:lastPrinted").text(), Qt::ISODate).toTimeZone(QTimeZone::systemTimeZone()).toString("yyyy/MM/dd hh:mm"));
        ui.EdittimeEdit->setText(QDateTime::fromSecsSinceEpoch(AppRoot.firstChildElement("TotalTime").text().toLongLong() * 60 - 28800).toString("hh:mm:ss"));
    
        ui.PageCountEdit->setText(c8tzh("PowerPoint不具有该属性！"));
        ui.WordcountEdit->setText(AppRoot.firstChildElement("Words").text());
        ui.CharcountEdit->setText(c8tzh("PowerPoint不具有该属性！"));
        ui.LinecountEdit->setText("");
        ui.ParcountEdit->setText(AppRoot.firstChildElement("Paragraphs").text());
        ui.SlidecountEdit->setText(AppRoot.firstChildElement("Slides").text());
        ui.NotecountEdit->setText(AppRoot.firstChildElement("Notes").text());
        ui.HiddencountEdit->setText(AppRoot.firstChildElement("HiddenSlides").text());
        ui.MmclipcountEdit->setText(AppRoot.firstChildElement("MMClips").text());
        ui.PresformatEdit->setText(AppRoot.firstChildElement("PresentationFormat").text());
        ui.TemplateEdit->setText(AppRoot.firstChildElement("Template").text());
        ui.ScaleEdit->setText(c8tzh((AppRoot.firstChildElement("ScaleCrop").text() == "true") ? "是" : zhno));
        ui.LinksdirtyEdit->setText(c8tzh((AppRoot.firstChildElement("HyperlinksChanged").text() == "true") ? "是" : zhno));
        fileloaded = PPTX;
    }
    else
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("该拓展名暂不支持！"));
        goto Cleanup;
    }
  
Cleanup:
    zip.close();
    return;
}

void MetadataEditor::Load()
{   
    QFile file(filepath);
    if (!file.open(QIODevice::ReadWrite))
    {
        QString errorDetails = file.errorString();
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该文件：") + errorDetails);
        file.close();
        return;
    }
    ui.FilePath->setText(filepath);
    QByteArray header = file.read(16);
    file.close();

    if (header.startsWith("\xD0\xCF\x11\xE0\xA1\xB1\x1A\xE1"))
    {
        ui.VersionEdit->clear();
        ui.VersionEdit->setText(c8tzh("传统Office文件不具有该属性！"));
        ui.VersionEdit->setDisabled(true);
        LoadOld();
    }
    else
    {
        ui.VersionEdit->clear();
        ui.VersionEdit->setDisabled(false);
        LoadNew();
    }
}

void MetadataEditor::Save()
{
    if (fileloaded > PPT) 
    {
        QTemporaryDir tempDir;
        if (!tempDir.isValid())
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("保存失败：无法创建临时目录！"));
            return;
        }

        QString tempFile = tempDir.path() + "/temp." + filepath.last(4);
        if (!QFile::rename(filepath, tempFile))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("保存失败：无法复制原始文件！"));
            return;
        }

        QZipReader zipReader(tempFile);
        if (!zipReader.exists())
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("保存失败：无法打开临时文件！"));
            return;
        }

        QZipWriter zipWriter(filepath);
        if (zipWriter.status() != QZipWriter::NoError)
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("保存失败：无法创建输出文件！"));
            return;
        }

        UpdateElementText(CoreRoot, "dc:title", ui.TitleEdit->text());
        UpdateElementText(CoreRoot, "dc:subject", ui.SubjectEdit->text());
        UpdateElementText(CoreRoot, "cp:keywords", ui.KeywordsEdit->text());
        UpdateElementText(CoreRoot, "cp:category", ui.CategoryEdit->text());
        UpdateElementText(CoreRoot, "dc:description", ui.CommentsEdit->text());
        UpdateElementText(CoreRoot, "dc:creator", ui.AuthorEdit->text());
        UpdateElementText(CoreRoot, "cp:lastModifiedBy", ui.LastAuthorEdit->text());
        UpdateElementText(CoreRoot, "cp:revision", ui.RevnumberEdit->text());
        UpdateElementText(CoreRoot, "cp:version", ui.VersionEdit->text());
        UpdateElementText(AppRoot, "Application", ui.AppnameEdit->text());
        UpdateElementText(AppRoot, "Company", ui.CompanyEdit->text());
        UpdateElementText(AppRoot, "Manager", ui.ManagerEdit->text());
        UpdateElementText(CoreRoot, "dcterms:created", convertToIsoTime(ui.CreateDTMEdit->text()));
        UpdateElementText(CoreRoot, "dcterms:modified", convertToIsoTime(ui.LastsaveDTMEdit->text()));
        UpdateElementText(CoreRoot, "cp:lastPrinted", convertToIsoTime(ui.LastprintedEdit->text()));
        UpdateElementText(AppRoot, "TotalTime", convertToTotalTime(ui.EdittimeEdit->text()));
        UpdateElementText(AppRoot, "Template", ui.TemplateEdit->text());
        UpdateElementText(AppRoot, "ScaleCrop", ui.ScaleEdit->text() == c8tzh("是") ? "true" : "false");
        UpdateElementText(AppRoot, "HyperlinksChanged", ui.LinksdirtyEdit->text() == c8tzh("是") ? "true" : "false");

        if (fileloaded == DOCX)
        {
            UpdateElementText(AppRoot, "Pages", ui.PageCountEdit->text());
            UpdateElementText(AppRoot, "Words", ui.WordcountEdit->text());
            UpdateElementText(AppRoot, "Characters", ui.CharcountEdit->text());
            UpdateElementText(AppRoot, "Lines", ui.LinecountEdit->text());
            UpdateElementText(AppRoot, "Paragraphs", ui.ParcountEdit->text());
        }
        else if (fileloaded == PPTX)
        {
            UpdateElementText(AppRoot, "Words", ui.WordcountEdit->text());
            UpdateElementText(AppRoot, "Paragraphs", ui.ParcountEdit->text());
            UpdateElementText(AppRoot, "Slides", ui.SlidecountEdit->text());
            UpdateElementText(AppRoot, "Notes", ui.NotecountEdit->text());
            UpdateElementText(AppRoot, "HiddenSlides", ui.HiddencountEdit->text());
            UpdateElementText(AppRoot, "MMClips", ui.MmclipcountEdit->text());
            UpdateElementText(AppRoot, "PresentationFormat", ui.PresformatEdit->text());
        }

        foreach(QZipReader::FileInfo fileInfo, zipReader.fileInfoList())
        {
            if (fileInfo.filePath == "docProps/core.xml")
                zipWriter.addFile("docProps/core.xml", CoreXml.toByteArray());
            else if (fileInfo.filePath == "docProps/app.xml")
                zipWriter.addFile("docProps/app.xml", AppXml.toByteArray());
            else
                zipWriter.addFile(fileInfo.filePath, zipReader.fileData(fileInfo.filePath));
        }

        QMessageBox::information(this, c8tzh("提示"), c8tzh("保存成功！"));
        tempDir.remove();
    }
    else
    {
        IStorage* pStorage = NULL;
        IPropertySetStorage* pPropSetStg = NULL;
        IPropertyStorage* pPropStg = NULL;
        HRESULT hr = S_OK;
        const w8* name = reinterpret_cast<const w8*>(filepath.utf16());
        if (FAILED(hr = StgOpenStorage(name, NULL, STGM_DIRECT | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, NULL, 0, &pStorage)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该复合文件！"));
            goto cleanup;
        }
        if (FAILED(hr = pStorage->QueryInterface(IID_IPropertySetStorage, (void**)&pPropSetStg)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法请求接口！"));
            goto cleanup;
        }

        if (FAILED(hr = pPropSetStg->Open(fmtidSummaryInfo, STGM_READWRITE | STGM_SHARE_EXCLUSIVE, &pPropStg)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该复合文件摘要信息属性集！"));
            goto cleanup;
        }
        SetPropVariantString(sipropvar[PIDSI_TITLE - 2], ui.TitleEdit->text());
        SetPropVariantString(sipropvar[PIDSI_SUBJECT - 2], ui.SubjectEdit->text());
        SetPropVariantString(sipropvar[PIDSI_KEYWORDS - 2], ui.KeywordsEdit->text());
        SetPropVariantString(sipropvar[PIDSI_COMMENTS - 2], ui.CommentsEdit->text());
        SetPropVariantString(sipropvar[PIDSI_AUTHOR - 2], ui.AuthorEdit->text());
        SetPropVariantString(sipropvar[PIDSI_LASTAUTHOR - 2], ui.LastAuthorEdit->text());
        SetPropVariantString(sipropvar[PIDSI_REVNUMBER - 2], ui.RevnumberEdit->text());
        SetPropVariantString(sipropvar[PIDSI_APPNAME - 2], ui.AppnameEdit->text());
        SetPropVariantString(sipropvar[PIDSI_TEMPLATE - 2], ui.TemplateEdit->text());
        sipropvar[PIDSI_CREATE_DTM - 2].filetime = QStringToFILETIME(ui.CreateDTMEdit->text());
        sipropvar[PIDSI_LASTSAVE_DTM - 2].filetime = QStringToFILETIME(ui.LastsaveDTMEdit->text());
        sipropvar[PIDSI_LASTPRINTED - 2].filetime = QStringToFILETIME(ui.LastprintedEdit->text());
        sipropvar[PIDSI_EDITTIME - 2].filetime = QStringToEditTime(ui.EdittimeEdit->text());
        sipropvar[PIDSI_WORDCOUNT - 2].lVal = ui.WordcountEdit->text().toInt();
        sipropvar[PIDSI_CHARCOUNT - 2].lVal = ui.CharcountEdit->text().toInt();

        if (FAILED(hr = pPropStg->WriteMultiple(ARRAYSIZE(sipropspec), sipropspec, sipropvar, PID_FIRST_USABLE))) 
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法写入摘要信息属性集！"));
            goto cleanup;
        }
        if (FAILED(hr = pPropStg->Commit(STGC_DEFAULT)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法保存摘要信息属性集！"));
            goto cleanup;
        }
        pPropStg->Release();
        pPropStg = NULL;

        if (FAILED(pPropSetStg->Open(fmtidDocSummaryInfo, STGM_READWRITE | STGM_SHARE_EXCLUSIVE, &pPropStg)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法打开该复合文件文档摘要信息属性集！"));
            goto cleanup;
        }
        SetPropVariantString(dsipropvar[PIDDSI_CATEGORY - 2], ui.CategoryEdit->text());
        SetPropVariantString(dsipropvar[PIDDSI_COMPANY - 2], ui.CompanyEdit->text());
        SetPropVariantString(dsipropvar[PIDDSI_MANAGER - 2], ui.ManagerEdit->text());
        SetPropVariantString(dsipropvar[PIDDSI_PRESFORMAT - 2], ui.PresformatEdit->text());
        dsipropvar[PIDDSI_LINECOUNT - 2].lVal = ui.LinecountEdit->text().toInt();
        dsipropvar[PIDDSI_PARCOUNT - 2].lVal = ui.ParcountEdit->text().toInt();
        dsipropvar[PIDDSI_SLIDECOUNT - 2].lVal = ui.SlidecountEdit->text().toInt();
        dsipropvar[PIDDSI_NOTECOUNT - 2].lVal = ui.NotecountEdit->text().toInt();
        dsipropvar[PIDDSI_HIDDENCOUNT - 2].lVal = ui.HiddencountEdit->text().toInt();
        dsipropvar[PIDDSI_MMCLIPCOUNT - 2].lVal = ui.MmclipcountEdit->text().toInt();
        dsipropvar[PIDDSI_SCALE - 2].boolVal = ui.ScaleEdit->text() == c8tzh("是") ? VARIANT_TRUE : VARIANT_FALSE;
        dsipropvar[PIDDSI_LINKSDIRTY - 2].boolVal = ui.LinksdirtyEdit->text() == c8tzh("是") ? VARIANT_TRUE : VARIANT_FALSE;

        if (FAILED(hr = pPropStg->WriteMultiple(ARRAYSIZE(dsipropspec), dsipropspec, dsipropvar, PID_FIRST_USABLE)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法写入文档摘要信息属性集！"));
            goto cleanup;
        }
        if (FAILED(hr = pPropStg->Commit(STGC_DEFAULT)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法保存文档摘要信息属性集！"));
            goto cleanup;
        }
        if (FAILED(hr = pStorage->Commit(STGC_DEFAULT)))
        {
            QMessageBox::critical(this, c8tzh("错误"), c8tzh("无法保存更改！"));
            goto cleanup;
        }
        QMessageBox::information(this, c8tzh("提示"), c8tzh("保存成功！"));

    cleanup:
        for (int i = 0; i < ARRAYSIZE(sipropvar); ++i) 
            PropVariantClear(&sipropvar[i]);   
        for (int i = 0; i < ARRAYSIZE(dsipropvar); ++i) 
            PropVariantClear(&dsipropvar[i]);
        if (pPropStg) 
            pPropStg->Release();
        if (pPropSetStg) 
            pPropSetStg->Release();
        if (pStorage) 
            pStorage->Release();
    }
}

void MetadataEditor::SetLinesReadOnly(b8 state)
{
    if (state == false)
    {
        ui.TitleEdit->setReadOnly(false);
        ui.SubjectEdit->setReadOnly(false);
        ui.KeywordsEdit->setReadOnly(false);
        ui.CategoryEdit->setReadOnly(false);
        ui.CommentsEdit->setReadOnly(false);
        ui.AuthorEdit->setReadOnly(false);
        ui.LastAuthorEdit->setReadOnly(false);
        ui.RevnumberEdit->setReadOnly(false);
        ui.VersionEdit->setReadOnly(false);
        ui.AppnameEdit->setReadOnly(false);
        ui.CompanyEdit->setReadOnly(false);
        ui.ManagerEdit->setReadOnly(false);
        ui.CreateDTMEdit->setReadOnly(false);
        ui.LastsaveDTMEdit->setReadOnly(false);
        ui.LastprintedEdit->setReadOnly(false);
        ui.EdittimeEdit->setReadOnly(false);
        ui.TemplateEdit->setReadOnly(false);
        ui.ScaleEdit->setReadOnly(false);
        ui.LinksdirtyEdit->setReadOnly(false);

        if (fileloaded == DOC || fileloaded == DOCX)
        {
            ui.PageCountEdit->setReadOnly(false);
            ui.WordcountEdit->setReadOnly(false);
            ui.CharcountEdit->setReadOnly(false);
            ui.LinecountEdit->setReadOnly(false);
            ui.ParcountEdit->setReadOnly(false);
        }
        else if (fileloaded == PPT || fileloaded == PPTX)
        {
            ui.WordcountEdit->setReadOnly(false);
            ui.ParcountEdit->setReadOnly(false);
            ui.SlidecountEdit->setReadOnly(false);
            ui.NotecountEdit->setReadOnly(false);
            ui.HiddencountEdit->setReadOnly(false);
            ui.MmclipcountEdit->setReadOnly(false);
            ui.PresformatEdit->setReadOnly(false);
        } 
    }
    else
    {
        ui.TitleEdit->setReadOnly(true);
        ui.SubjectEdit->setReadOnly(true);
        ui.KeywordsEdit->setReadOnly(true);
        ui.CategoryEdit->setReadOnly(true);
        ui.CommentsEdit->setReadOnly(true);
        ui.AuthorEdit->setReadOnly(true);
        ui.LastAuthorEdit->setReadOnly(true);
        ui.RevnumberEdit->setReadOnly(true);
        ui.VersionEdit->setReadOnly(true);
        ui.AppnameEdit->setReadOnly(true);
        ui.CompanyEdit->setReadOnly(true);
        ui.ManagerEdit->setReadOnly(true);
        ui.CreateDTMEdit->setReadOnly(true);
        ui.LastsaveDTMEdit->setReadOnly(true);
        ui.LastprintedEdit->setReadOnly(true);
        ui.EdittimeEdit->setReadOnly(true);
        ui.PageCountEdit->setReadOnly(true);
        ui.WordcountEdit->setReadOnly(true);
        ui.CharcountEdit->setReadOnly(true);
        ui.LinecountEdit->setReadOnly(true);
        ui.ParcountEdit->setReadOnly(true);
        ui.SlidecountEdit->setReadOnly(true);
        ui.NotecountEdit->setReadOnly(true);
        ui.HiddencountEdit->setReadOnly(true);
        ui.MmclipcountEdit->setReadOnly(true);
        ui.PresformatEdit->setReadOnly(true);
        ui.TemplateEdit->setReadOnly(true);
        ui.ScaleEdit->setReadOnly(true);
        ui.LinksdirtyEdit->setReadOnly(true);
    }
}

void MetadataEditor::SelectFileButtonClicked()
{
    QString fp = QFileDialog::getOpenFileName
    (
        this,                       
        c8tzh("选择文件"),
        QStandardPaths::writableLocation(QStandardPaths::DesktopLocation),
        c8tzh("Office文档 (*.doc *.docx *.xls *.xlsx *.ppt *.pptx)")
    );

    if (!fp.isEmpty())
    {
        filepath = fp;
        Load();
        if (fileloaded)
        {
            ui.EditButton->setDisabled(false);
            ui.ExitEditButton->setDisabled(true);
            ui.SaveButton->setDisabled(true);
            ui.DeleteAllButton->setDisabled(false);
        }
    }
}

void MetadataEditor::EditButtonClicked()
{
    editting = true;
    SetLinesReadOnly(false);
    ui.EditButton->setDisabled(true);
    ui.ExitEditButton->setDisabled(false);
    ui.SaveButton->setDisabled(false);
    setWindowTitle(title + c8tzh(" *编辑状态"));
}

void MetadataEditor::ExitEditButtonClicked()
{
    editting = false;
    SetLinesReadOnly(true);
    ui.EditButton->setDisabled(false);
    ui.ExitEditButton->setDisabled(true);
    ui.SaveButton->setDisabled(true);
    setWindowTitle(title);
    Load();
}

void MetadataEditor::SaveButtonClicked()
{
    if (fileloaded == NONE)
    {
        QMessageBox::critical(this, c8tzh("错误"), c8tzh("保存失败：没有加载任何文件！"));
        return;
    }
    else
        Save();
}

void MetadataEditor::DeleteAllButtonClicked()
{
    ui.TitleEdit->setText("");
    ui.SubjectEdit->setText("");
    ui.KeywordsEdit->setText("");
    ui.CategoryEdit->setText("");
    ui.CommentsEdit->setText("");
    ui.AuthorEdit->setText("");
    ui.LastAuthorEdit->setText("");
    ui.RevnumberEdit->setText("");
    ui.AppnameEdit->setText("");
    ui.CompanyEdit->setText("");
    ui.ManagerEdit->setText("");
    ui.CreateDTMEdit->setText("1999/12/31 23:59");
    ui.LastsaveDTMEdit->setText("1999/12/31 23:59");
    ui.LastprintedEdit->setText("1999/12/31 23:59");
    ui.EdittimeEdit->setText("");
    ui.PageCountEdit->setText("0");
    ui.WordcountEdit->setText("0");
    ui.CharcountEdit->setText("0");
    ui.LinecountEdit->setText("0");
    ui.ParcountEdit->setText("0");
    ui.SlidecountEdit->setText("0");
    ui.NotecountEdit->setText("0");
    ui.HiddencountEdit->setText("0");
    ui.MmclipcountEdit->setText("0");
    ui.PresformatEdit->setText("");
    ui.TemplateEdit->setText("");
    ui.ScaleEdit->setText(c8tzh("是"));
    ui.LinksdirtyEdit->setText(c8tzh("是"));
    Save();
    Load();
}

void MetadataEditor::AboutButtonClicked()
{
    AboutWidget* about = new AboutWidget();
    about->show();
}

void MetadataEditor::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasUrls() && event->mimeData()->urls().count() == 1) 
    {
        QFileInfo fi(event->mimeData()->urls().first().toLocalFile());
        if (fi.isFile()) 
            event->acceptProposedAction();
    }
}

void MetadataEditor::dragMoveEvent(QDragMoveEvent* event)
{
    if (event->mimeData()->hasUrls() && event->mimeData()->urls().count() == 1)
    {
        QFileInfo fi(event->mimeData()->urls().first().toLocalFile());
        if (fi.isFile())
            event->acceptProposedAction();
    }
}

void MetadataEditor::dropEvent(QDropEvent* event)
{
    const QMimeData* mimeData = event->mimeData();

    if (mimeData->hasUrls() && mimeData->urls().count() == 1) 
    {
        QString fp = mimeData->urls().first().toLocalFile();
        QFileInfo fi(fp);

        if (fi.isFile()) 
        {
            HandleDroppedFile(fp);  
            event->acceptProposedAction();
        }
    }
}

void MetadataEditor::HandleDroppedFile(const QString& fp)
{
    filepath = fp;
    Load();
    if (fileloaded)
    {
        ui.EditButton->setDisabled(false);
        ui.ExitEditButton->setDisabled(true);
        ui.SaveButton->setDisabled(true);
        ui.DeleteAllButton->setDisabled(false);
    }
}
