#include <mutex>
#include <stdio.h>
#include <thread>
#include <windows.h>
#include <conio.h>

using std::thread;

void fillbin();
void displaybin();

std::mutex m;
long seek = 0;
bool running = true;

int main(){
	remove("file.bin");
	thread fill(fillbin);
	thread read(displaybin);
	getch();
	running = false;
	printf("\nquitting...");
	
	fill.join();
	read.join();
}

void fillbin(){
	while(running){
		FILE* ptr = fopen("file.bin","ab");
		char integers[256];
		for(int i = 0; i < 256; i++){
			integers[i] = rand()%256;
		}
		
		m.lock();
		printf("writing...\n");
		fwrite(integers,sizeof(char),256,ptr);
		printf("done writing\n");
		m.unlock();
		Sleep(3000);
		fclose(ptr);
	}
}

void displaybin(){
	while(running){
		FILE* ptr = fopen("file.bin","rb");
		fseek(ptr,seek,SEEK_SET);
		int counter = 0;
		
		m.lock();
		while(ptr!=NULL && !feof(ptr)){
			int read = fgetc(ptr);
			if(read==-1){
				break;
			}else{
				printf("%d ",read);
				counter++;
			}
		}
		seek+=counter;
		printf("\n%d bytes written since last read\n%d bytes total\n", counter, seek);
		m.unlock();
		Sleep(3000);
		fclose(ptr);
	}
}