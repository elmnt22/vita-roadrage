#ifndef SCROOBY_RVECTOR_H
#define SCROOBY_RVECTOR_H

// rVector<T>: Scrooby's growable array (vtable { dtor }), size 0x14. Instantiated in the XML TU
// (game/XMLNode.cpp: rVector<XMLNode *> 0x8011E240, rVector<XMLAttribute *> 0x8011E2A8) and in
// FeResourceManager. Same template as the copy in scrooby/FeResourceManager.h (which should
// include this header instead; until then a TU can only include one of the two).

template <class T>
class rVector {
public:
    rVector() : m_data(0), m_size(0), m_capacity(0), m_grow(10) {}
    virtual ~rVector() { Clear(); }

    void Clear() {
        delete[] m_data;
        m_data = 0;
        m_size = 0;
        m_capacity = 0;
    }
    void Insert(const T& item, int index);
    static void Copy(T& dst, const T& src) { dst = src; }
    void Resize(int capacity) {
        T* data = new T[capacity];
        if (m_size > capacity) {
            m_size = capacity;
        }
        for (int i = 0; i < m_size; i++) {
            data[i] = m_data[i];
        }
        delete[] m_data;
        m_data = data;
        m_capacity = capacity;
    }
    // Defined in the XML parser TU (src/game/XMLNode.cpp), not here: the XMLTree TU calls them
    // out of line.
    int GetSize();
    T operator[](int index);

    T* m_data;      // 0x4
    int m_size;     // 0x8
    int m_capacity; // 0xC
    int m_grow;     // 0x10
};

template <class T>
void rVector<T>::Insert(const T& item, int index) {
    if (m_size + 1 > m_capacity) {
        Resize(m_size + m_grow);
    }
    for (int i = m_size; i > index; i--) {
        m_data[i + 1] = m_data[i];
    }
    m_data[index] = item;
    m_size++;
}

#endif
