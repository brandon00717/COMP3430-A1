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

    // process file
    lseek(inputFile, 0x0, SEEK_SET);
    read(inputFile, &magicNumber, 4);
    printf("Magic Number: %x\n", magicNumber);

    return 0;
}

