#include<stdio.h>
#include<stdlib.h>
#define DISK_SIZE 100
typedef struct block{
	int file_id;
	int next;
}Block;

Block disk[DISK_SIZE];
bool allocate_linked(int file_id,int file_size){
	int allocated_blocks=0;
	int previous_block=-1;
	for(int i=0;i<DISK_SIZE&&allocated_blocks<file_size;i++){
		if(disk[i].file_id==0){
			disk[i].file_id=file_id;
			
			if(previous_block!=-1){
			disk[previous_block].next=i;
			}
			previous_block=i;
			allocated_blocks++;
		}		
	}
	if(allocated_blocks!=file_size){
		printf("cannot allocate file %d. not enough space.\n",file_id);
		return false;
	}
disk[previous_block].next=-1;
	printf("file %d allocated with %d block.\n",file_id,file_size);
	return true;
}
void deallocate_linked(int file_id){
	for(int i=0;i<DISK_SIZE;i++){
		if(disk[i].file_id==file_id){
			disk[i].file_id=0;
			disk[i].next=-1;
		}
	}
	printf("file %d deallocated.\n",file_id);
}
void display_linked_disk(){
	for(int i=0;i<DISK_SIZE;i++){
		printf("block %d:file_id=%d,next=%d\n",i,disk[i].file_id,disk[i].next);
	}
	printf("\n");
}
int main(){
	printf("\t\t*Linked Allocation Technique*\n");
	for (int i=0;i<DISK_SIZE;i++){
		disk[i].file_id=0;
		disk[i].next=-1;
	}
	allocate_linked(1,10);
	allocate_linked(2,5);
	display_linked_disk();
	
	deallocate_linked(1);
	display_linked_disk();
	
	allocate_linked(3,7);
	display_linked_disk();
	printf("saugat dahal");
	return 0;
}
