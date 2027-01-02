/*// File : MemLeaks.hpp

// --------------------------------------------------------------------------------------
//
// Overload the "new" and the "delete" operator
// New also stores each call with the file and row number in the code in a list.
// Delete deletes this entry again.
// If a new is called without an associated delete, this line is not recorded and output in the debug
// window at the end of the program.
// This is how memory leaks with file names and line numbers are found.
//
// (c) 2004 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _MEMLEAKS_HPP_
#define _MEMLEAKS_HPP_

#include <stdlib.h>
#include <windows.h>


// Structure containing information on a new call
//
typedef struct
{
    std::uint32_t	address;
    std::uint32_t	size;
    char	file[64];
    std::uint32_t	line;
} ALLOC_INFO;

// Functions for adding and removing allocated memory
//
typedef list<ALLOC_INFO*> AllocList;

AllocList *allocList;

void AddTrack(std::uint32_t addr,  std::uint32_t asize,  const char *fname, std::uint32_t lnum)
{
    ALLOC_INFO *info;

    if(!allocList)
    {
        allocList = new(AllocList);
    }

    info = new(ALLOC_INFO);
    info->address = addr;
    strncpy(info->file, fname, 63);
    info->line = lnum;
    info->size = asize;
    allocList->insert(allocList->begin(), info);
};

void RemoveTrack(std::uint32_t addr)
{
    AllocList::iterator i;

    if(!allocList)
        return;

    for(i = allocList->begin(); i != allocList->end(); i++)
    {
        if((*i)->address == addr)
        {
            allocList->remove((*i));
            break;
        }
    }
};

void DumpUnfreed()
{
    AllocList::iterator i;
    std::uint32_t totalSize = 0;
    char buf[1024];

    if(!allocList)
        return;

    for(i = allocList->begin(); i != allocList->end(); i++)
    {
        sprintf(buf, "%-50s:\t\tLINE %d,\t\tADDRESS %d\t%d unfreed\n",
                (*i)->file, (*i)->line, (*i)->address, (*i)->size);
        OutputDebugString(buf);
        totalSize += (*i)->size;
    }

    sprintf(buf, "-----------------------------------------------------------\n");
    OutputDebugString(buf);
    sprintf(buf, "Total Unfreed: %d bytes\n", totalSize);
    OutputDebugString(buf);
};

// Operators overloading
//

#ifndef NDEBUG

    // New overload
    //
    inline void * __cdecl operator new(unsigned int size, const char *file, int line)
    {
        void *ptr = (void *)malloc(size);
        AddTrack((std::uint32_t)ptr, size, file, line);
        return(ptr);
    };

    // delete overloaded
    //
    inline void __cdecl operator delete(void *p)
    {
        RemoveTrack((std::uint32_t)p);
        free(p);
    };
#endif


// A new command is generated for the debug mode, which also outputs the filename and line number of the
// code line that calls the new function.
#ifndef NDEBUG
#define DEBUG_NEW new(__FILE__, __LINE__)
#else
#define DEBUG_NEW new
#endif

// Replace normal new call with DEBUG_NEW
#define new DEBUG_NEW

#endif
*/
