// UNIT-NOTE: the real TU is Scrooby's XML parser, .text 0x8011DF58-0x8011EC3C, .data
// 0x8024B680-0x8024B710 (RTTI names and the vtables of XMLParser, XMLNode and the two rVectors),
// .sdata 0x802A4D50-0x802A4D90 ("", "Root" and RTTI). It covers the end of the provisional unit
// game/AsyncFileLoader.cpp (0x8011DF58-0x8011E240), game/rVector_XMLNode___.cpp,
// game/rVector_XMLAttribute___.cpp, this unit and the start of game/Console_tFunction.cpp
// (0x8011E55C-0x8011EC3C); those units include this file. XMLTree (0x8011EC3C-0x8011F438) is a
// TU of its own (it re-pools "" at 0x802A4D90), kept in game/Console_tFunction.cpp.
// Built optimised for size like the scrooby/ TUs.
#ifndef XMLNODE_CPP_INCLUDED
#define XMLNODE_CPP_INCLUDED
#pragma optimize_for_size on

// FeAllocatesMemory::operator new(size_t, int) (0x8011DEE0) is a real out-of-line function here
// (the null check after `new` uses its result register directly).
#define FEALLOCATESMEMORY_OUT_OF_LINE_NEW
#include "scrooby/XMLTree.h"

// TODO(header): MSL C
extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
// end TODO(header)

extern "C" int lbl_802A4D48; // Scrooby heap for the XML nodes (game/AsyncFileLoader.cpp)

// Every function of this TU is paired by @rename (it is included by several units, in
// different places).
// @rename 0x8011DF9C GetSize__24rVector<P12XMLAttribute>Fv
// @rename 0x8011DFA4 Insert__24rVector<P12XMLAttribute>FRCP12XMLAttributei
// @rename 0x8011E094 __vc__24rVector<P12XMLAttribute>Fi
// @rename 0x8011E0A4 GetSize__18rVector<P7XMLNode>Fv
// @rename 0x8011E0AC Insert__18rVector<P7XMLNode>FRCP7XMLNodei
// @rename 0x8011E19C __vc__18rVector<P7XMLNode>Fi
// NONMATCHING: 96% (in game/AsyncFileLoader.cpp): `li r5,10` is scheduled after the vtable addi in the inlined rVector constructors; no member order or init style tried reproduces it.
// @rename 0x8011E1AC __ct__7XMLNodeFv
// @rename 0x8011E240 __dt__18rVector<P7XMLNode>Fv
// @rename 0x8011E2A8 __dt__24rVector<P12XMLAttribute>Fv
// @rename 0x8011E8E0 __ct__12XMLAttributeFv

// The XMLTree TU (below) calls these out of line.
#pragma auto_inline off

// @rename 0x8011DF58 GetName__12XMLAttributeFv
FeStringBuffer XMLAttribute::GetName() {
    return m_name;
}

// @rename 0x8011DF78 GetValue__12XMLAttributeFv
FeStringBuffer XMLAttribute::GetValue() {
    return m_value;
}

template <class T>
int rVector<T>::GetSize() {
    return m_size;
}

template <class T>
T rVector<T>::operator[](int index) {
    return m_data[index];
}

// ~XMLNode reads the vectors through inline accessors.
template <class T>
inline int InlineSize(rVector<T>& v) {
    return v.m_size;
}
template <class T>
inline T& InlineAt(rVector<T>& v, int i) {
    return v.m_data[i];
}

#pragma auto_inline reset

// NONMATCHING: 95%: the target tests `this` twice (addic.) for each inlined rVector member destructor and has a 0x40 frame (0x38 here).
// @rename 0x8011E310 __dt__7XMLNodeFv
XMLNode::~XMLNode() {
    int i;
    int count = InlineSize(m_attributes);
    for (i = 0; i < count; i++) {
        XMLAttribute* attribute = InlineAt(m_attributes, i);
        if (attribute) {
            delete attribute;
        }
    }
    count = InlineSize(m_children);
    for (i = 0; i < count; i++) {
        if (InlineAt(m_children, i)) {
            delete InlineAt(m_children, i);
        }
    }
}

#pragma auto_inline off

// @rename 0x8011E474 GetName__7XMLNodeFv
FeStringBuffer XMLNode::GetName() {
    return m_name;
}

// @rename 0x8011E498 GetAttributes__7XMLNodeFv
rVector<XMLAttribute*>* XMLNode::GetAttributes() {
    return &m_attributes;
}

// @rename 0x8011E4A0 GetChildren__7XMLNodeFv
rVector<XMLNode*>* XMLNode::GetChildren() {
    return &m_children;
}

// NONMATCHING: 97%: the same rVector constructor scheduling as XMLNode::XMLNode.
// @rename 0x8011E4A8 __ct__9XMLParserFv
XMLParser::XMLParser() {}

// @rename 0x8011E55C __dt__9XMLParserFv
XMLParser::~XMLParser() {}

// @rename 0x8011E5C4 Parse__9XMLParserFPci
XMLNode* XMLParser::Parse(char* buffer, int size) {
    m_unk4 = "";
    XMLNode* root = new (lbl_802A4D48) XMLNode;
    root->m_name = "Root";
    root->m_type = XMLNode::TYPE_ELEMENT;
    XMLNode* node = ParseNode(&buffer);
    while (node) {
        if (node->m_type == XMLNode::TYPE_ELEMENT || node->m_type == XMLNode::TYPE_EMPTY) {
            XMLNode* child = node;
            root->m_children.Insert(child, root->m_children.m_size);
        } else {
            delete node;
        }
        node = ParseNode(&buffer);
    }
    return root;
}

#pragma auto_inline reset

// NONMATCHING: 99.5%: the GetTag() temporary sits at 0x14(r1) in the target (0x10 here).
// @rename 0x8011E6A0 ParseNode__9XMLParserFPPc
XMLNode* XMLParser::ParseNode(char** cursor) {
    FeStringBuffer tag = GetTag(cursor);
    if (strlen(tag.c_str()) != 0) {
        XMLNode* node = CreateNode(tag);
        if (node) {
            if (node->m_type == XMLNode::TYPE_ELEMENT) {
                XMLNode* child = ParseNode(cursor);
                while (child) {
                    if (child->m_type == XMLNode::TYPE_ELEMENT || child->m_type == XMLNode::TYPE_EMPTY) {
                        XMLNode* item = child;
                        node->m_children.Insert(item, node->m_children.m_size);
                    } else {
                        delete child;
                    }
                    child = ParseNode(cursor);
                }
                return node;
            }
            if (node->m_type == XMLNode::TYPE_EMPTY) {
                return node;
            }
            if (node->m_type == XMLNode::TYPE_UNKNOWN) {
                return node;
            }
            if (node->m_type == XMLNode::TYPE_DECLARATION) {
                return node;
            }
        }
    }
    return 0;
}

// @rename 0x8011E80C GetTag__9XMLParserFPPc
FeStringBuffer XMLParser::GetTag(char** cursor) {
    FeStringBuffer tag;
    tag.Reserve(0x80);
    char c = **cursor;
    while (c != '<' && c != 0) {
        (*cursor)++;
        c = **cursor;
    }
    (*cursor)++;
    c = **cursor;
    while (c != '>' && c != 0) {
        tag += c;
        (*cursor)++;
        c = **cursor;
    }
    return tag;
}

// NONMATCHING: 94%: the target saves one more register (r28) and moves its temporaries by 4 bytes; `delete node` gets a second null check here.
// @rename 0x8011E920 CreateNode__9XMLParserFR14FeStringBuffer
XMLNode* XMLParser::CreateNode(FeStringBuffer& tag) {
    XMLNode* node = new (lbl_802A4D48) XMLNode;
    node->m_type = XMLNode::TYPE_ELEMENT;
    node->m_name = tag.Token(' ');
    if (node->m_name.Contains('/')) {
        // a closing tag
        if (node) {
            delete node;
        }
        return 0;
    }
    if (node->m_name.Contains('?') || node->m_name.Contains('!')) {
        node->m_type = XMLNode::TYPE_DECLARATION;
        return node;
    }
    bool more = true;
    while (more) {
        FeStringBuffer text = tag.Token(' ');
        if (text != "") {
            XMLAttribute* attribute = new (lbl_802A4D48) XMLAttribute;
            attribute->m_name = text.Token('=');
            if (text.Contains('"')) {
                text.Token('"');
                if (!text.Contains('"')) {
                    // the value contains spaces: take the rest of it from the tag
                    text += ' ';
                    text += tag.Token('"');
                    text += '"';
                    if (tag.Contains(' ')) {
                        tag.Token(' ');
                    } else if (tag.Contains('/')) {
                        text += tag.Token('/');
                        text += '/';
                    }
                }
                attribute->m_value = text.Token('"');
            } else {
                attribute->m_value = text.Token('"');
            }
            node->m_attributes.Insert(attribute, node->m_attributes.m_size);
            if (text.Contains('/')) {
                node->m_type = XMLNode::TYPE_EMPTY;
            }
        } else {
            more = false;
        }
    }
    return node;
}

// ---------------------------------------------------------------------------------------------
// XMLTree TU: .text 0x8011EC3C-0x8011F438, .data 0x8024B708-0x8024B738, .sdata 0x802A4D90-0x802A4DB8.
// Its users (FeTextStyle and the other scrooby TUs) call it out of line.
#pragma auto_inline off

// @rename 0x8011EC3C __ct__7XMLTreeFv
XMLTree::XMLTree() {
    m_root = 0;
    m_current = m_root;
    m_child = m_current;
}

// @rename 0x8011EC94 __ct__7XMLTreeFP7XMLNode
XMLTree::XMLTree(XMLNode* node) {
    m_root = 0;
    m_current = node;
    m_child = m_current;
}

// @rename 0x8011ECEC __dt__7XMLTreeFv
XMLTree::~XMLTree() {
    m_current = 0;
    m_child = 0;
    if (m_root) {
        delete m_root;
    }
    m_root = 0;
}

// @rename 0x8011ED80 Parse__7XMLTreeFPciPCc
bool XMLTree::Parse(char* buffer, int size, const char* root) {
    if (m_root) {
        delete m_root;
    }
    XMLParser parser;
    m_root = parser.Parse(buffer, size);
    m_unk10 = "";
    return SetRoot(root);
}

// @rename 0x8011EE20 SetRoot__7XMLTreeFPCc
bool XMLTree::SetRoot(const char* name) {
    m_current = 0;
    if (m_root) {
        rVector<XMLNode*>* children = m_root->GetChildren();
        int count = children->GetSize();
        for (int i = 0; i < count; i++) {
            if ((*children)[i]->GetName().EqualsNoCase(name)) {
                m_current = (*children)[i];
                m_child = m_current;
                return true;
            }
        }
    }
    m_current = 0;
    m_child = m_current;
    return false;
}

// @rename 0x8011EEF4 Find__7XMLTreeFPCc
bool XMLTree::Find(const char* name) {
    if (m_current == 0) {
        m_child = 0;
        return false;
    }
    rVector<XMLNode*>* children = m_current->GetChildren();
    int count = children->GetSize();
    for (int i = 0; i < count; i++) {
        if ((*children)[i]->GetName().EqualsNoCase(name)) {
            m_child = (*children)[i];
            return true;
        }
    }
    m_child = 0;
    return false;
}

// @rename 0x8011EFC0 Select__7XMLTreeFi
bool XMLTree::Select(int index) {
    if (m_current == 0) {
        m_child = 0;
        return false;
    }
    rVector<XMLNode*>* children = m_current->GetChildren();
    if (index < children->GetSize()) {
        m_child = (*children)[index];
        return true;
    }
    m_child = 0;
    return false;
}

// @rename 0x8011F040 GetName__7XMLTreeFR14FeStringBuffer
int XMLTree::GetName(FeStringBuffer& name) {
    name = m_child->GetName();
    return name.Length();
}

// @rename 0x8011F094 GetAttribute__7XMLTreeFPCcR14FeStringBuffer
int XMLTree::GetAttribute(const char* name, FeStringBuffer& value) {
    if (m_child == 0) {
        value = "";
        return 0;
    }
    rVector<XMLAttribute*>* attributes = m_child->GetAttributes();
    if (attributes == 0) {
        value = "";
        return 0;
    }
    int count = attributes->GetSize();
    for (int i = 0; i < count; i++) {
        XMLAttribute* attribute = (*attributes)[i];
        if (attribute->GetName().EqualsNoCase(name)) {
            value = attribute->GetValue();
            return value.Length();
        }
    }
    value = "";
    return 0;
}

// @rename 0x8011F1A0 GetAttribute__7XMLTreeFPCcRi
bool XMLTree::GetAttribute(const char* name, int& value) {
    FeStringBuffer text;
    if (GetAttribute(name, text) == 0) {
        value = 0;
        return false;
    }
    value = atoi(text.c_str());
    return true;
}

// @rename 0x8011F22C GetAttribute__7XMLTreeFPCcRb
bool XMLTree::GetAttribute(const char* name, bool& value) {
    FeStringBuffer text;
    if (GetAttribute(name, text) == 0) {
        return false;
    }
    text.ToUpper();
    if (strcmp(text.c_str(), "TRUE") == 0) {
        value = true;
    } else {
        value = false;
    }
    return true;
}

// @rename 0x8011F2D4 GetChildren__7XMLTreeFPCc
XMLTree* XMLTree::GetChildren(const char* name) {
    if (m_current == 0) {
        return 0;
    }
    rVector<XMLNode*>* children = m_current->GetChildren();
    int count = children->GetSize();
    for (int i = 0; i < count; i++) {
        if ((*children)[i]->GetName().EqualsNoCase(name)) {
            return new (lbl_802A4D48) XMLTree((*children)[i]);
        }
    }
    return 0;
}

// @rename 0x8011F3AC GetChild__7XMLTreeFi
XMLTree* XMLTree::GetChild(int index) {
    if (m_current == 0) {
        return 0;
    }
    rVector<XMLNode*>* children = m_current->GetChildren();
    if (index < children->GetSize()) {
        return new (lbl_802A4D48) XMLTree((*children)[index]);
    }
    return 0;
}

#pragma auto_inline reset

#endif
