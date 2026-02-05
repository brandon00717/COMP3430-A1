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
    uint16_t programHeaderSize;
    uint16_t programHeaderEntries;
    uint16_t sectionHeaderSize;
    uint16_t sectionHeaderEntries;
    uint16_t sectionHeaderStringTable;
}elfHeader;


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

    // check file
    fileName = argv[1];
    int inputFile = open(fileName, O_RDONLY);
    if (inputFile == -1) {
        printf("Error opening File.\n");
        exit(EXIT_FAILURE);
    }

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

    // skip the ELF Version (4 bytes)
    lseek(inputFile, 8, SEEK_CUR); // cursor now at 0x010 after seek

    return 0;
}

