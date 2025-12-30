//
// Created by Administrator on 2025/12/29.
//

#ifndef EMBEDDEDFILE_H
#define EMBEDDEDFILE_H

#include <windows.h>

struct EmbeddedFile {
    const unsigned char *data;
    size_t size;

    [[nodiscard]] std::string ToString() const {
        char ret[size + 1];
        for (int i = 0; i < size; i++) {
            ret[i] = data[i];
        }
        ret[size] = '\0';
        return ret;
    }
};

inline EmbeddedFile GetEmbeddedFile(const int resourceId, const char *type) {
    const auto hRes = FindResource(nullptr, MAKEINTRESOURCE(resourceId), type);
    if (!hRes) {
        return {nullptr, 0};
    }
    const HGLOBAL hMem = LoadResource(nullptr, hRes);
    return {
        static_cast<unsigned char *>(LockResource(hMem)),
        static_cast<size_t>(SizeofResource(nullptr, hRes))
    };
}

#endif // EMBEDDEDFILE_H
