#include "Movie.h"


Movie::Movie(){}

Movie::~Movie(){}

Movie::Movie(string name){
  m_myTitle = name;
  SetType("Movie");
}


void Movie::CallMyTitle(){
  cout << "My type is " << GetType() << endl;
  cout << "I am a " << GetType() << " named " << m_myTitle << endl;
}

void Movie::DescribeMe(){
  cout << "I am a box office success" << endl;
}