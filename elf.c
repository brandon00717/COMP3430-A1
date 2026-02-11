//-----------------------------------------
// NAME: Brandon Narine
// STUDENT NUMBER: 7894367
// COURSE: COMP 3430, SECTION: A01
// INSTRUCTOR: Saulo dos Santos
// ASSIGNMENT: assignment 1, QUESTION: question 1
//
// REMARKS: This program reads and prints the results of a binary (ELF).
//
//-----------------------------------------

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/file.h>
#include <unistd.h>

#define MACHINE_MULTIPLIER 32

// Data structure to hold ELF header information
typedef struct ELF_HEADER
{
    uint8_t machineType;
    uint8_t endianness;
    uint8_t operatingSystem;
    uint16_t objectFileType;
    uint16_t instructionArch;
    uint64_t entryPointAddress;
    uint64_t programHeaderAddress;
    uint64_t sectionHeaderAddress;
    uint16_t programHeaderSize;
    uint16_t programHeaderEntries;
    uint16_t sectionHeaderSize;
    uint16_t sectionHeaderEntries;
    uint16_t sectionHeaderStringTable;
}elfHeader;

typedef struct PROGRAM_HEADER{
    uint64_t segmentType;
    uint64_t segmentOffset;
    uint64_t virtualAddress;
    uint64_t size;
}programHeader;

typedef struct SECTION_HEADER {
    uint32_t nameOffset;
    uint32_t type;
    uint64_t virtualAddress;
    uint64_t offset;
    uint64_t size;
} sectionHeader;

// Entry point to program
int main(int argc, char *argv[]) {

    // Variables for program
    elfHeader *elfHeader = malloc(sizeof(elfHeader));
    uint32_t magicNumber = 0;
    char* endianness;
    char* fileName;

    //check the argument count to ensure we get a file passed
    if (argc < 2) {
        printf("Please ensure a file is passed as input. \n");
        exit(EXIT_FAILURE);

    }

    // check and process file
    fileName = argv[1];
    int inputFile = open(fileName, O_RDONLY);
    if (inputFile == -1) {
        printf("Error opening File.\n");
        exit(EXIT_FAILURE);
    }
    printf("ELF Header:\n");
    // check magic number
    lseek(inputFile, 0x0, SEEK_SET); // cursor at 0x00
    read(inputFile, &magicNumber, 4); // cursor now at 0x04 after read
    //printf("Magic Number: %x\n", magicNumber);

    // check for machine type compliance
    read(inputFile, &elfHeader->machineType, 1); // cursor now at 0x05 after read
    if (elfHeader->machineType == 1) {
        printf("%d-bit Machine Type is not supported.\n", elfHeader->machineType);
        exit(EXIT_FAILURE);
    }
    printf("Machine type is %d-bit.\n", elfHeader->machineType*MACHINE_MULTIPLIER);

    // read the endianness of the file
    read(inputFile, &elfHeader->endianness, 1); // cursor now at 0x06 after read
    if (elfHeader->endianness == 1) {
        endianness = "Little";
    } else {
        endianness = "Big";
    }
    printf("Endianness is %s.\n", endianness);

    // skip the ELF Version number
    lseek(inputFile, 1, SEEK_CUR); // cursor now at 0x07 after seek

    // read OS data
    read(inputFile, &elfHeader->operatingSystem, 1); // cursor now at 0x08 after read
    printf("Compiled for: 0x%02X (Operating System)\n", elfHeader->operatingSystem);

    // skip the ABI Version (1-byte) and the padding bytes (7-bytes)
    lseek(inputFile, 8, SEEK_CUR); // cursor now at 0x010 after seek

    // Read object file type
    read(inputFile, &elfHeader->objectFileType, 2); // cursor now at 0x12 after read
    printf("Object file type is 0X%02X.\n", elfHeader->objectFileType);

    // Read instruction architecture
    read(inputFile, &elfHeader->instructionArch, 2); // cursor now at 0x14 after read
    printf("Compiled for: 0x%02X (ISA).\n", elfHeader->instructionArch);

    // skip the ELF Version (4 bytes)
    lseek(inputFile, 4, SEEK_CUR); // cursor now at 0x18 after seek
    // read the entry point to the program, 8 bytes since its only possible to have 64 bit machine type
    read(inputFile, &elfHeader->entryPointAddress, 8); // cursor now at 0x20 after read
    printf("Entry point address is 0x%016lu.\n", elfHeader->entryPointAddress);

    // read the start of the program header table
    read(inputFile, &elfHeader->programHeaderAddress, 8); // cursor now at 0x28 after read
    printf("Program header table starts at 0x%016lu.\n", elfHeader->programHeaderAddress);

    // read the start of the section header table
    read(inputFile, &elfHeader->sectionHeaderAddress, 8); // cursor now at 0x30 after read

    // skip the flags entry (4 bytes) and the ELF header size entry (2 bytes)
    lseek(inputFile, 6, SEEK_CUR); // cursor now at 0x36 after read

    // read the program header table size
    read(inputFile, &elfHeader->programHeaderSize, 2); // cursor now at 0x38 after read

    // read the number of entries in the program header table
    read(inputFile, &elfHeader->programHeaderEntries, 2); // cursor now at 0x3A after read
    printf("There are %d program headers, each has %d bytes\n", elfHeader->programHeaderEntries, elfHeader->programHeaderSize);

    // read the section header table size
    read(inputFile, &elfHeader->sectionHeaderSize, 2); // cursor now at 0x3C after read

    // read the number of entries in the section header table
    read(inputFile, &elfHeader->sectionHeaderEntries, 2); // cursor now at 0x3E after read
    printf("There are %d section headers, each has %d bytes\n", elfHeader->sectionHeaderEntries, elfHeader->sectionHeaderSize);

    // read the section header table entry that contains the section names
    read(inputFile, &elfHeader->sectionHeaderStringTable, 2); // cursor now at 0x40 after read which is End of ELF File
    printf("The section header string table is %d\n", elfHeader->sectionHeaderStringTable);

    return 0;
}

