// 2. 예외클래스.h: 예외클래스를 인라인으로 정의합니다.
#pragma once
#include <iostream>
#include <string>
#include <exception>
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의합니다. 
namespace jingahyun2693303
{
// 예외클래스는 std::exception을 공개적으로 상속합니다.
    class myException : public std::exception
    {
// private 멤버변수 std::string형
        std::string message;
// public
    public:
// -생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기)
        myException(const std::string& m = "exception message")
        : message{m}{}
// -const get 접근함수: std::string형 멤버변수를 리턴
        const std::string& getMessage() const {return message;}
    };
}
