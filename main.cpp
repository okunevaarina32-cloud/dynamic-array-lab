#include <iostream>
#include "DynamicArray.h"
using namespace std;
int main(){ DynamicArray a(3); a.set(0,10); a.set(1,20); a.set(2,30); cout<<"Начальный массив: "; a.print(); a.pushBack(40); cout<<"После добавления 40: "; a.print(); DynamicArray b(2); b.set(0,1); b.set(1,2); DynamicArray sum=a+b; DynamicArray diff=a-b; cout<<"Сумма: "; sum.print(); cout<<"Разность: "; diff.print(); }
