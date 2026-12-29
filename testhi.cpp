#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include<cctype>

using namespace std;
class Thunk{
private:
    char *hi;
public:
    Thunk(const Thunk&);
    Thunk(const char*);
    Thunk();
    // Thunk(const char *s);
    void display() const;
    void get_length() const;
    Thunk & operator=(const Thunk&);
    Thunk & operator=(Thunk&&);
    Thunk operator-();
    bool operator==(const Thunk&) const;
    Thunk operator+(const Thunk&) const;
    ~Thunk();
};

Thunk::Thunk(const char *s): hi{nullptr}{if(s == nullptr){hi = new char [1]; *hi = '\0';}else{hi = new char[strlen(s)+1]; strcpy(hi, s);}}
Thunk Thunk::operator-(){
    char *m  = new char [strlen(hi) +1]; 
    for(int i {}; i< strlen(hi); ++i){
        *(m+i) = *(hi+strlen(hi)-i-1);
    } 
    *(m+strlen(hi)) = '\0';
    Thunk temp {m}; 
    delete [] m;
    return temp;
}

Thunk::Thunk():hi{nullptr}{hi = new char [1]; *hi = '\0';}
Thunk::Thunk(const Thunk &source): hi{nullptr}{hi = new char[strlen(source.hi)+1]; strcpy(hi, source.hi);}
Thunk &Thunk::operator=(const Thunk& rhs){
    if(this == &rhs){return *this;}
    delete hi;
    hi = new char [strlen(rhs.hi)+1];
    strcpy(hi,rhs.hi);
    return *this;
}
Thunk &Thunk::operator=(Thunk&& rhs){ // more eff for temp objs
    if(this ==&rhs){return *this;}
    delete hi; // v imp to free up shi if not the same shi on lhs and rhs
    hi = rhs.hi;
    rhs.hi = nullptr;
    return *this;
}
bool Thunk::operator==(const Thunk& rhs) const{
    for(int i{}; i < strlen(hi); ++i){
        if(*(hi+i) != *(rhs.hi)){return false;}
        
    }
    return true;
}

Thunk Thunk::operator+(const Thunk& rhs) const{
    int size = strlen(hi) + strlen(rhs.hi) + 1; //+1 for the \0 term
    char *c = new char [size];
    strcpy(c, hi); //due to c style string, strcpy is reqd cuz its an array
    strcat(c, rhs.hi);
    Thunk foo {c};
    delete [] c;
    return foo;
}


//destructor
Thunk::~Thunk(){delete [] hi;} // cstyle string - array


void Thunk::display() const{for(int i{}; i <strlen(hi);++i){cout <<*(hi+i); cout;};cout << endl;}
void Thunk::get_length() const{cout << "Length: " << strlen(hi) << endl;}

int main(){
    Thunk gayson {"duma"};
    gayson.get_length();
    Thunk hilo;
    hilo = gayson;  
    gayson = Thunk{"ayo retard"};
    hilo.display(); gayson.display();
    Thunk nosyag;
    nosyag = -gayson;
    nosyag.display();
    cout << boolalpha << (nosyag == gayson) << endl;
    (nosyag+gayson).display();
    return 0;
}