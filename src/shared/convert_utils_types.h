/* Shared converter utility interface types.
   KeyValue follows the released CoD2 shader utility declaration; the CoD4
   material_xenon GetValues body confirms its two-pointer, eight-byte layout. */
#ifndef CONVERTER_UTILS_TYPES_H
#define CONVERTER_UTILS_TYPES_H

struct KeyValue {
    const char *key;
    const char **value;
};

#endif
