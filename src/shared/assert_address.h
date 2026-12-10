#ifndef ASSERT_ADDRESS_H
#define ASSERT_ADDRESS_H

struct AddressInfo {
    unsigned address;
    char moduleName[64];
    char bestFunction[64];
    char bestFunctionFilename[64];
    unsigned bestFunctionAddress;
    char bestLineFilename[64];
    unsigned bestLineAddress;
    unsigned bestLineNumber;
};

#endif
