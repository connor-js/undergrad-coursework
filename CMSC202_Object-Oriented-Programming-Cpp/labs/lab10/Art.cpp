#include "Art.h"

Art::Art(){}
 
Art::~Art(){}

void Art::CallMyType(){}

string Art::GetType(){
    return m_myType;
}

void Art::SetType(string type){
    m_myType = type;
}