// Fixed copy of queue-circular.cpp (the professor's original is kept as-is for the "spot the error" drill).
// Changes: the indices are renamed f and r so they no longer clash with the front() and rear() methods,
// MAX is defined, and a small main() shows the wrap-around.
#include <iostream>
#define MAX 5
using namespace std;

class queue{
private:
	int size,f,r;
	int items[MAX];
public:
	queue();
	bool enqueue(int);
	bool dequeue();
	int front();
	int rear();
};

queue::queue(){
	size = 0;
	f = 0;
	r = -1;
}

bool queue::enqueue(int x){
	if(size==MAX)
		return false;
	r = (r+1)%MAX;
	items[r] = x;
	size++;
	return true;
}

bool queue::dequeue(){
	if(size==0)
		return false;
	f = (f + 1)%MAX;
	size--;
	return true;
}

int queue::front(){
	return items[f];
}

int queue::rear(){
	return items[r];
}

int main(){
	queue q;
	for(int i=1; i<=5; i++) q.enqueue(i*10);   // 10 20 30 40 50 (full)
	cout<<"enqueue(60) when full: "<<(q.enqueue(60) ? "ok" : "rejected")<<endl;
	q.dequeue();                               // removes 10
	q.dequeue();                               // removes 20
	q.enqueue(60);                             // wraps around into slot 0
	q.enqueue(70);                             // slot 1
	cout<<"front: "<<q.front()<<endl;          // 30
	cout<<"rear: "<<q.rear()<<endl;            // 70
	return 0;
}
