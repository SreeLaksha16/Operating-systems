/* file: file_allocations.c
   Three simple simulations (contiguous, indexed, linked).
*/
#include <stdio.h>

void contiguous() {
    int disk[20] = {0}, start = 5, length = 6, i;
    printf("Contiguous allocation: allocate length %d at start %d\n", length, start);
    for (i = start; i < start+length; i++) disk[i] = 1;
    printf("Disk map: ");
    for (i = 0; i < 20; i++) printf("%d", disk[i]);
    printf("\n");
}

void indexed() {
    int index_block[10] = {-1}, blocks[20] = {0}, i;
    int file_blocks[] = {3,7,11,15};
    int file_blocks_count = 4;
    printf("Indexed allocation: index block points to blocks: ");
    for (i = 0; i < file_blocks_count; i++) {
        index_block[i] = file_blocks[i];
        printf("%d ", index_block[i]);
        blocks[file_blocks[i]] = 1;
    }
    printf("\nDisk map: ");
    for (i = 0; i < 20; i++) printf("%d", blocks[i]);
    printf("\n");
}

void linked_alloc() {
    int next[20], i;
    for (i = 0; i < 20; i++) next[i] = -1;
    int file_chain[] = {2,8,14,17};
    int count = 4;
    for (i = 0; i < count-1; i++) next[file_chain[i]] = file_chain[i+1];
    next[file_chain[count-1]] = -1;
    printf("Linked allocation chain: ");
    for (i = 0; i < count; i++) printf("%d -> ", file_chain[i]);
    printf("NULL\n");
}

int main() {
    contiguous();
    indexed();
    linked_alloc();
    return 0;
}

