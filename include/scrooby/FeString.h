#ifndef SCROOBY_FESTRING_H
#define SCROOBY_FESTRING_H

// TODO(header): the 8-byte string class Scrooby passes by value (heap copy + length). Its code is in
// the provisional unit game/AsyncFileLoader.cpp (0x8011D2F0..); the real class name is unknown.
// Created by the FeText worker (owner of the FeText TU); the owner of 0x8011D2F0 may take it over.
class FeString {
public:
    FeString();                                     // 0x8011D2F0
    FeString(const FeString& other);                // 0x8011D300
    ~FeString();                                    // 0x8011D344
    FeString& operator=(const FeString& other);     // 0x8011D398
    const char* c_str() const;                      // 0x8011D5B4
    void Set(const char* string, int length = -1);  // 0x8011D634 (copy; -1 = strlen)

    FeString& operator=(const char* string) {
        Set(string);
        return *this;
    }

    char* m_data;  // 0x0
    int m_length;  // 0x4
};

#endif
