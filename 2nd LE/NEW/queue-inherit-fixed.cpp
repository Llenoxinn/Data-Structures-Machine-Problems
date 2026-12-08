// Fixed copy of queue-inherit.cpp (the professor's original is kept as-is for the "spot the error" drill).
// Changes: a small array list is included so the file compiles on its own, and main() uses the queue's
// own operations. With private inheritance, push_front(), erase() and getItem() stay hidden from main().
#include <iostream>
#define MAX 10
using namespace std;

class list{
protected:
	int items[MAX];
	int size;
public:
	list(){ size = 0; }
	bool push_back(int x){
		if(size==MAX) return false;
		items[size++] = x;
		return true;
	}
	bool push_front(int x){
		if(size==MAX) return false;
		for(int i=size; i>0; i--) items[i] = items[i-1];
		items[0] = x;
		size++;
		return true;
	}
	bool erase(int pos){
		if(pos<0 || pos>=size) return false;
		for(int i=pos; i<size-1; i++) items[i] = items[i+1];
		size--;
		return true;
	}
	int getItem(int pos){ return items[pos]; }
};

class queue : private list{
public:
	bool enqueue(int x){return list::push_back(x);}
	bool dequeue(){return list::erase(0);}
	int rear(){return list::getItem(size-1);}
	int front(){return list::getItem(0);}
};

int main(){
	queue q;
	q.enqueue(5);
	q.enqueue(7);
	q.enqueue(9);
	q.dequeue();                       // removes 5
	cout<<"front: "<<q.front()<<endl;  // 7
	cout<<"rear: "<<q.rear()<<endl;    // 9
	// q.push_front(1);  // would not compile: list's members are private in queue
	return 0;
}
