#include "hmalloc.h"
#include <unistd.h>   // sbrk
#include <stdio.h>
#include <string.h>   // memset
#include <stdint.h>   // uintptr_t

//metadata
typedef struct block_header {
    int length;
  //next block in list
    struct block_header *next; 
} block_header;

//block_header head
void *free_list = NULL;

//traverse - Start at free list head, visit/print the length of each area in free pool. Each entry = new line.

void traverse() {
    block_header *cur = (block_header *)free_list;
    int idx = 0;

    while (cur != NULL) {
        printf("Index: %d, Address: %p, Length: %d\n", idx, (void *)cur, cur->length);
        cur = cur->next;
        idx++;
    }
}


// Helper - allocate raw block from sbrk.

static block_header *request_from_os(int bytes){
  // space for header
    size_t total = sizeof(block_header) + (size_t)bytes;
    void *prev_brk = sbrk((intptr_t) total);
    if(prev_brk == (void *) -1){
        return NULL;
    }
    block_header *hdr = (block_header *) prev_brk;
    hdr->length = bytes;
    hdr->next = NULL;
    return hdr;
}

// hmalloc - search list for a block with specific size, then allocate. 

void *hmalloc(int bytes_to_allocate){
    if(bytes_to_allocate <= 0){
        return NULL;
    }

    block_header *prev = NULL;
    block_header *cur = (block_header *) free_list;

    //search alg
    while(cur != NULL){
        if(cur->length >= bytes_to_allocate){
	  // remove and set head
            if(prev == NULL){
                free_list = cur->next;
            } else {
                prev->next = cur->next;
            }
            cur->next = NULL; 
            // return pointer
            return (void *) ((char *)cur + sizeof(block_header));
        }
        prev = cur;
        cur = cur->next;
    }

    //make new block
    block_header *newblk = request_from_os(bytes_to_allocate);
    if(newblk == NULL){
        return NULL; 
    }
    return (void *) ((char *)newblk + sizeof(block_header));
}

//hcalloc - hmalloc but clears allocated area
void *hcalloc(int bytes_to_allocate){
    void *p = hmalloc(bytes_to_allocate);
    if(p == NULL) return NULL;
    memset(p, 0, (size_t) bytes_to_allocate);
    return p;
}

// hfree - frees block
void hfree(void *ptr){
    if(ptr == NULL) return;

    block_header *hdr = (block_header *) ((char *)ptr - sizeof(block_header));

    hdr->next = (block_header *) free_list;
    free_list = (void *) hdr;
}
