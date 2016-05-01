#include "xml.h"
#include "common.h"

XmlSection XmlDocSection;


bool XmlSection::isValid()
{
    return !el.isNull();
}

QString XmlSection::name()
{
	return el.nodeName();
}


XmlSection XmlSectionList::getSection(int index)
{
    QDomNode node = ls.item(index);
    XmlSection section;
    section.node = node;
    section.el = node.toElement();
    return section;
}


////////////////////////////////////////////////////////////////////////////////////
// Xml
////////////////////////////////////////////////////////////////////////////////////

XmlSection Xml::createRoot(QString rootName)
{
    if( !m_doc.documentElement().isNull() ) return XmlSection();

    m_root.el = m_doc.createElement(rootName);
    m_root.node = m_doc.appendChild(m_root.el);

    m_root.m_doc = &m_doc;

    return m_root;
}


Xml::Xml() : m_doc("ijhXML")
{
    m_path = "";
}

// Open XML file with spicified name
Xml::Xml(QString path, QString doctype ) : m_doc(doctype)
{
    m_path = path;

};

// Actualy open and parse XML file
bool Xml::parse(QString rootNode)
{
    QFile xml_file( m_path );
    if( !xml_file.open(QIODevice::ReadOnly))
    {
        Common::printError(QString("Xml::parse(): file %1 can't be opened!").arg(m_path));
		return false;
    }

    QString errorStr;
    int errorLine;
    int errorColumn;

    if( !m_doc.setContent(&xml_file, false, &errorStr, &errorLine, &errorColumn) )
    {
        Common::printError(QString("Xml::parse(): While parsing %1! %2 [line:%3, col:%4]").arg(m_path).arg(errorStr).arg(errorLine).arg(errorColumn));
		return false;
    }

    m_root.el = m_doc.documentElement();
    m_root.node = m_doc.firstChild();

    while(m_root.node.toElement().nodeName() != rootNode)
        m_root.node = m_root.node.nextSibling();



    // Q_ASSERT( m_root.el == m_root.node.toElement() );

    return true;
}

// Actualy parse XML buffer
bool Xml::parse( const char* buffer, int size )
{
    QByteArray text( buffer, size );

    // append EOS
    text.append("\0x0");

    return parse(text);
}


// Actualy parse XML buffer
bool Xml::parse(QByteArray buffer)
{
    if( !m_doc.setContent( buffer ) )
        return false;

    m_root.el = m_doc.documentElement();
    m_root.node = m_doc.firstChild();

//    Q_ASSERT( m_root.el == m_root.node.toElement() ); // trash ??

    return true;
}


// Write all changes with XML document
bool Xml::write()
{
    QFile file( m_path );

    if( !file.open(QIODevice::WriteOnly))
	return false;

    QTextStream ts( &file );
    ts << m_doc.toString();


    return true;
}

// Create new section (or returns existing) of XML file. Must call "write" to save this change
XmlSection XmlSection::createSection( QString name )
{
    XmlSection new_section = getSection( name );
    if( new_section.isValid() ) return new_section;

    new_section.el = m_doc->createElement( name );
    new_section.node = node.appendChild(new_section.el);

    new_section.m_doc = m_doc;

    return new_section;
}

// Create new section (or returns existing) of XML file. Must call "write" to save this change
bool XmlSection::removeSection( QString name )
{
    XmlSection section = getSection( name );
	if( !section.isValid() ) return false;

    node.removeChild(section.el);
	section.el.clear();

    return true;
}

XmlSection XmlSection::getParent()
{
    XmlSection section;
    section.el = node.parentNode().toElement();
    section.node = node.parentNode();

    section.m_doc = m_doc;

    return section;
}


// Obtain single section of XML file. If there is many sections
// this function will return only first of them
// To obtain all must call "getSections"
XmlSection XmlSection::getSection(QString name )
{
    QDomNodeList l;

    l = el.elementsByTagName(name);

    XmlSection section;
    section.el = l.item(0).toElement();
    section.node = l.item(0);

    return section;
}

// Get list of sections with same name
XmlSectionList XmlSection::getSections(QString name )
{
    XmlSectionList ls;
    ls.ls = el.elementsByTagName(name);
    return ls;
}

// Get list of sections children
XmlSectionList XmlSection::getChildrenSections()
{
	XmlSectionList ls;
    ls.ls = el.childNodes();

	return ls;
}

int XmlSection::getChildrenSectionsCount()
{
    XmlSectionList ls;
    return el.childNodes().count();
}



// Create string parameter (attribute) of specified section in XML file.
// Must call "write" to save this change
void XmlSection::setParamString( QString param, QString value )
{
    el.setAttribute(param, value);
}

// Create floating point parameter (attribute) of specified section in XML file.
// Must call "write" to save this change
void XmlSection::setParamFloat( QString param, float value )
{
    el.setAttribute(param, value);
}

// Create integer parameter (attribute) of specified section in XML file.
// Must call "write" to save this change
void XmlSection::setParamInt( QString param, int value )
{
    el.setAttribute(param, value);
}

// Create boolean parameter (attribute) of specified section
void XmlSection::setParamBool( QString param, bool value )
{
    el.setAttribute(param, (int) value);
}


// Obtain count of parameters (attributes) of specified section in XML file
int XmlSection::getParamsCount()
{
    return el.attributes().count();
}

// Obtain string parameter (attribute) of specified section in XML file by given index
QString XmlSection::getParamByIndex( int index )
{
    if( index >= el.attributes().count())
        return QString();
    return el.attributes().item(index).toAttr().name();
}


// Obtain string parameter (attribute) of specified section in XML file
QString XmlSection::getParamString( QString param )
{
    return el.attribute(param);
}

// Obtain integer parameter (attribute) of specified section in XML file
int XmlSection::getParamInt( QString param )
{
    QVariant variant(el.attribute(param));
    return variant.toInt();
}

// Obtain floating point parameter (attribute) of specified section
float XmlSection::getParamFloat(QString param )
{
    QVariant variant(el.attribute(param));
    return variant.toFloat();
}

// Obtain boolean parameter (attribute) of specified section
bool XmlSection::getParamBool(QString param )
{
    QVariant variant(el.attribute(param));
    return variant.toBool();
}
