#include<iostream>
using namespace std;

const int EMPTY = 0 , OCCUPIED = 1 , DELETED = 2;
int *table;
int *states;
int tableSize;
int num = 0;
int mode = 1;

int hashFunc1(int key){
	return key % size;
}

int hashFunc2(int key){
	return 7- key % 7;
}

int hashFuncCall(int j, int k){
	if(mode == 1){
		return (hashFunc1(k) + j) % tableSize; 
	}
	else if(mode == 2){
		return (hashFunc1(k) + j*j) % tableSize; 
	}
	else{
		return (hashFunc1(k) + j * hashFunc2(k)) % tableSize
	}
}

void init(){
	
}
