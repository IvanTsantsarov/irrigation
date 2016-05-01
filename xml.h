#ifndef XML_H
#define XML_H

#include <QString>
#include <QFile>
#include <QDomDocument>
#include <QTextStream>
#include <QVariant>

class XmlSectionList;

class XmlSection
{
    QDomDocument* m_doc;

    friend class Xml;
    friend class XmlSectionList;

    QDomElement el;
    QDomNode node;
	bool operator == (XmlSection section){ return el == section.el && node == section.node; }
	bool operator != (XmlSection section){ return el != section.el || node != section.node; }
public:
    bool isValid();
	QString name();

    // Create new section of XML file. Must call "write" to save this change
    XmlSection createSection( QString name );

    // remove specified section and all its entries and subsections
    bool removeSection( QString name);

    XmlSection getParent();

    // Obtain single section of XML file. If there is many sections
    // this function will return only first of them
    // To obtain all must call "getSections"
    XmlSection getSection(QString name );

    // Get list of sections with same name
    XmlSectionList getSections(QString name );

    // Get list of sections children
    XmlSectionList getChildrenSections();

    // get count of children sections
    int getChildrenSectionsCount();

    // Create string parameter (attribute) of specified section
    // Must call "write" to save this change
    void setParamString( QString param, QString value );

    // Create floating point parameter (attribute) of specified section
    // Must call "write" to save this change
    void setParamFloat( QString param, float value );

    // Create integer parameter (attribute) of specified section
    // Must call "write" to save this change
    void setParamInt( QString param, int value );

    // Create boolean parameter (attribute) of specified section
    // Must call "write" to save this change
    void setParamBool( QString param, bool value );

    // Obtain count of parameters (attributes) of specified section
    int getParamsCount();

    // Obtain string parameter (attribute) of specified section in XML file by given index
    QString getParamByIndex( int index );


    // Obtain string parameter (attribute) of specified section
    QString getParamString( QString param );

    // Obtain integer parameter (attribute) of specified section
    int getParamInt( QString param );

    // Obtain floating point parameter (attribute) of specified section
    float getParamFloat(QString param);

    // Obtain boolean parameter (attribute) of specified section
    bool getParamBool(QString param );

};

class XmlSectionList
{
    friend class XmlSection;
    QDomNodeList ls;

public:

    XmlSection getSection(int index);
    int lengh()  { return ls.length(); }
};

extern XmlSection XmlDocSection;

class Xml
{
    QString m_path;
    QString m_doctype;
    QDomDocument m_doc;
    XmlSection m_root;


public:
    QString getPath(){ return m_path; }

    void setPath(QString path) { m_path = path; }

    XmlSection getRoot(){ return m_root; }
    XmlSection createRoot(QString rootName = "root");

    Xml();

    // Open XML file with spicified name
    Xml(QString path, QString doctype = "ijhXML" );

    // Actualy open and parse XML file
    bool parse(QString rootNode);

    // Actualy parse XML buffer
    bool parse( const char* buffer, int size );

    // Actualy parse XML buffer
    bool parse(QByteArray buffer);

    // Write all changes with XML document
    bool write();
};

#endif // XML_H
