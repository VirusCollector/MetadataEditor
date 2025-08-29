#pragma once
#include "MetadataEditor.h"
QString convertToIsoTime(const QString& displayTime)
{
    QDateTime dt = QDateTime::fromString(displayTime, "yyyy/MM/dd hh:mm");
    if (!dt.isValid()) 
        return QDateTime::fromString("1970/01/01 00:00", "yyyy/MM/dd hh:mm").toString(Qt::ISODate);
    return dt.toUTC().toString(Qt::ISODate);
}

QString convertToTotalTime(const QString& editTime)
{
    QTime time = QTime::fromString(editTime, "hh:mm:ss");
    if (!time.isValid()) 
        time = QTime::fromString("00:00:00", "hh:mm:ss");
    qint64 totalMinutes = time.hour() * 60 + time.minute();
    return QString::number(totalMinutes);
}

QString FILETIMEToQString(FILETIME ft, bool Edittime = false)
{
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    qint64 msSince1601 = uli.QuadPart / 10000;
    if (uli.QuadPart == 0)
        return QString("");
    if (Edittime)
        return QDateTime::fromMSecsSinceEpoch(msSince1601 - 28800000LL).toString("hh:mm:ss");
    else
        return QDateTime::fromMSecsSinceEpoch(msSince1601 - 11644473600000LL).toString("yyyy/MM/dd hh:mm");
}

FILETIME QStringToFILETIME(const QString& timeStr)
{
    QDateTime dtLocal = QDateTime::fromString(timeStr, "yyyy/MM/dd hh:mm");
    if (!dtLocal.isValid())
        dtLocal = QDateTime::fromString("1970/01/01 00:00", "yyyy/MM/dd hh:mm");
    
    dtLocal.setTimeZone(QTimeZone(8 * 3600)); 
    QDateTime dtUTC = dtLocal.toUTC();

    SYSTEMTIME st;
    st.wYear = dtUTC.date().year();
    st.wMonth = dtUTC.date().month();
    st.wDay = dtUTC.date().day();
    st.wHour = dtUTC.time().hour();
    st.wMinute = dtUTC.time().minute();
    st.wSecond = dtUTC.time().second();
    st.wMilliseconds = 0;

    FILETIME ft;
    SystemTimeToFileTime(&st, &ft);
    return ft;
}

FILETIME QStringToEditTime(const QString& editTime) 
{
    QTime time = QTime::fromString(editTime, "hh:mm:ss");
    if (!time.isValid()) 
        time = QTime(0, 0);
    
    ULONGLONG totalTime = (time.hour() * 3600 + time.minute() * 60 + time.second()) * 10000000LL;
    FILETIME ft;
    ft.dwLowDateTime = (DWORD)(totalTime & 0xFFFFFFFF);
    ft.dwHighDateTime = (DWORD)(totalTime >> 32);
    return ft;
}

void UpdateElementText(QDomElement& parent, const QString& tagName, const QString& text)
{
    QDomElement element = parent.firstChildElement(tagName);
    if (!element.isNull())
    {
        QDomNode child = element.firstChild();
        if (child.isText())
        {
            child.setNodeValue(text);
        }
        else
        {
            QDomText textNode = parent.ownerDocument().createTextNode(text);
            element.appendChild(textNode);
        }
    }
    else if (!text.isEmpty())
    {
        QDomElement newElement = parent.ownerDocument().createElement(tagName);
        QDomText textNode = parent.ownerDocument().createTextNode(text);
        newElement.appendChild(textNode);
        parent.appendChild(newElement);
    }
}

void SetPropVariantString(PROPVARIANT& propVar, const QString& text) 
{
    PropVariantClear(&propVar);
    propVar.vt = VT_LPSTR;
    QByteArray bytes = text.toLocal8Bit();
    propVar.pszVal = (LPSTR)CoTaskMemAlloc(bytes.size() + 1);
    if (propVar.pszVal)
        strcpy_s(propVar.pszVal, bytes.size() + 1, bytes.constData());
}
