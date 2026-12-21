#include "structures.hpp"
#include <cassert>
#include <vector>
#include <string>
#include <iostream>
int main(){
  DynamicArray<int> a; a.pushBack(1);a.pushBack(2);assert(a.size()==2&&a[1]==2);assert(a.eraseAt(0)&&a[0]==2);a.clear();assert(a.empty());
  LinkedStack<int> st;assert(!st.pop());st.push(1);st.push(2);assert(st.top()==2);assert(st.pop()&&st.top()==1);st.clear();assert(st.empty());
  CircularQueue<int> q(3);int out=-1;assert(!q.dequeue(out));assert(q.enqueue(1)&&q.enqueue(2)&&q.enqueue(3));assert(!q.enqueue(4));assert(q.dequeue(out)&&out==1);assert(q.enqueue(4));assert(q.dequeue(out)&&out==2);assert(q.dequeue(out)&&out==3);assert(q.dequeue(out)&&out==4);assert(q.empty());
  LinkedList<int> ll;assert(!ll.removeFirst(9));ll.pushFront(2);ll.pushFront(1);assert(ll.contains(2));assert(ll.removeFirst(1));assert(!ll.contains(1));assert(ll.popFront(out)&&out==2);assert(ll.size()==0);
  DoublyLinkedList<int> dl;dl.pushBack(1);dl.pushBack(2);assert(dl.contains(2));assert(dl.removeFirst(1));assert(dl.popFront(out)&&out==2);assert(dl.size()==0);
  BinarySearchTree<int> bst;for(int x:{50,30,70,20,40,60,80})bst.insert(x);assert(bst.contains(40));assert(bst.erase(50));assert(!bst.contains(50));assert(bst.contains(60)&&bst.contains(80));assert(!bst.erase(999));
  HashTable<int,std::string> ht(5);assert(ht.insert(1,"a")&&ht.insert(6,"b")&&ht.insert(11,"c"));std::string v;assert(ht.find(11,v)&&v=="c");assert(ht.erase(6));assert(!ht.find(6,v));assert(ht.find(11,v)&&v=="c");assert(ht.size()==2);HashTable<int,int> full(3);assert(full.insert(1,10)&&full.insert(2,20)&&full.insert(3,30));assert(full.erase(2));assert(full.find(1,out)&&full.find(3,out)&&full.size()==2);
  MinHeap<int> mn;for(int x:{5,2,8,1,3})mn.push(x);assert(mn.contains(8));for(int x:{1,2,3,5,8}){assert(mn.pop(out)&&out==x);}assert(!mn.pop(out));
  MaxHeap<int> mx;for(int x:{5,2,8,1,3})mx.push(x);assert(mx.contains(1));for(int x:{8,5,3,2,1}){assert(mx.pop(out)&&out==x);}assert(!mx.pop(out));
  AVLTree<int> avl;for(int x=1;x<=1000;++x)avl.insert(x);assert(avl.contains(500));assert(avl.erase(500));assert(!avl.contains(500));assert(avl.contains(1)&&avl.contains(1000));std::vector<int> sorted;avl.inorder([&](int x){sorted.push_back(x);});assert(sorted.size()==999&&sorted.front()==1&&sorted.back()==1000);for(const auto&seq:std::vector<std::vector<int>>{{30,20,10},{10,20,30},{30,10,20},{10,30,20}}){AVLTree<int> t;for(int x:seq)t.insert(x);std::vector<int> v2;t.inorder([&](int x){v2.push_back(x);});assert((v2==std::vector<int>{10,20,30}));assert(t.erase(20)&&!t.contains(20));}
  Graph g(4);assert(g.addEdge(0,1));assert(g.addEdge(0,2));assert((g.bfs(0)==std::vector<int>{0,1,2}));assert(g.dfs(0).size()==3);assert(!g.addEdge(0,0));
  WeightedGraph wg(3);assert(wg.addEdge(0,1,4));assert(wg.addEdge(1,2,2));auto d=wg.shortestDistances(0);assert(d[0]==0&&d[1]==4&&d[2]==6);
  std::cout<<"All C++ structure tests passed.\n";
}
