#include <iostream>
using namespace std;
 class Sample{
  int x,y;
  public:
      Sample(){
        x=0;
        y=0;
      }
      Sample(int a, int b){
       this->x=a;
       this->y=b;
      }
        void display(){
          cout<<"x= "<<x<<"y= "<<y<<endl;
        }
      Sample operator +(Sample obj){
        Sample temp;
        temp.x=x+obj.x;
        temp.y=y+obj.y;
        return temp;
      }
    }
      int main(){
        Sample s1(4,2);
        Sample s2(5,8);
        cout<<"object 1: ";
        s1.display();
        cout<<"object 2: ";
        s2.display();
        return 0;
      };

 