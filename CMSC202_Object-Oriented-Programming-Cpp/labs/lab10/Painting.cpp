#include "Painting.h"

Painting::Painting(){};


Painting::~Painting(){};


Painting::Painting(string title){
    m_myTitle = title;
    SetType("Painting");

}

void Painting::CallMyTitle(){
    cout << "My type is " << GetType() << endl;
    cout << "I am a beautiful " << GetType() << " named " << m_myTitle << endl;
}

void Painting::DescribeMe(){
    cout << "I am made of oil on canvas and look like I belong in a museum." << endl;
    

}
