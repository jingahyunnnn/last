// 1. 본인이름학번의 네임스페이스
// -본인이름학번 네임스페이스예: 이름이 김프로이고 학번이 3727500일 경우 KimPro3727500
// using 지시자는 cpp파일에서는 영역 { block } 안에서 사용, 헤더파일엔 using 지시자는 사용하지 않고 네임스페이스 지정자를 사용합니다.
// -using 지시자 예: { using namespace std; cout << "Enter your id: "; }
// -네임스페이스 지정자 예: std::cout << "Enter your id: ";

// 2. 예외클래스.h: 예외클래스를 인라인으로 정의합니다.
#pragma once
#include "myException.h"
namespace jingahyun2693303
{
class book
{
protected:
    std::string title;
    int id;    
    int price; 
    void testID()//id: 1~1000
    {
        if(id < 1 || id > 1000)
// 예외클래스는 std::exception을 공개적으로 상속합니다. 
            throw myException{"Invalid book id\n"};
    }
    void testPrice()//price: 0~50000 won
    {
        if (price < 0 || price > 50000)
            throw myException{"Invalid book price\n"};
    }
// public
public:
// private 멤버변수 std::string형
    book(const std::string& t = "no title yet", int d = 1, int p = 0)
    :title{t}, id{d}, price{p}
    {
        testID(); testPrice();
    }   
    void input(std::istream& is = std::cin)
    {//input: 매개변수를 std::istream&로, 기본값은 std::cin으로
     // std::cin -> is
        std::cout << "Enter book title: ";
        std::getline(is >> std::ws, title);//std::cin >> title;
        std::cout << "Enter book id: ";
        is >> id; testID();
        std::cout << "Enter book price: ";
        is >> price; testPrice();
    }
    friend std::istream& operator>>(std::istream& is, book& b)
    {//입력연산자>>: input함수를 이용
        b.input(is);        
        return is;
    }        
    void setID(int d){id = d; testID();}
    void setPrice(int p){price = p; testPrice();}
// -생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기)
    void setTitle(const std::string& t){title = t;}
    virtual void print(std::ostream& os = std::cout) const
    {// print: 매개변수를 std::ostream&로, 기본값은 std::cout으로, 
     // 공백채움문자설정(fill)과 출력폭(width)설정으로 변경하기
        os << title << "(" ;
        os.width(4); os.fill('0');
        os << id << "): " << price << " won\n";
    }
    friend std::ostream& operator<<(std::ostream& os, const book& b)
    {// 출력연산자<<: print함수를 이용
        b.print(os);
        return os;
    }
// -const get 접근함수: std::string형 멤버변수를 리턴
    const std::string& getTitle() const {return title;}
    int getID() const {return id;}
    virtual int getPrice() const {return price;}
    

    // 1-4. 전위증가연산자, 후위증가연산자를 this를 이용해서 구현하세요. 리턴형식도 참조가 필요하면 참조로 리턴하게 변경하세요.
    book operator++()
        {
            ++price;
            return *this;
        }
    book operator++(int)
        {
            book temp{*this};
            price++;
            return temp;
        }


    // 1-5. 복합할당연산자 +=를 구현하세요. 매개변수는 int, price에 매개변수를 더해줍니다. this를 이용하세요.
    book& operator+=(int p)
    {
        price += p;
        return *this;
    }


    friend bool operator==(const book& b1, const book& b2)
    {
        return b1.id == b2.id && b1.price == b2.price;
    }
    friend int operator+(const book& b1, const book& b2)
    {
        return b1.price + b2.price;
    }
    //가상소멸자
    virtual ~book(){} 
};
}

// 1. 본인이름학번의 네임스페이스
// -본인이름학번 네임스페이스예: 이름이 김프로이고 학번이 3727500일 경우 KimPro3727500
// using 지시자는 cpp파일에서는 영역 { block } 안에서 사용, 헤더파일엔 using 지시자는 사용하지 않고 네임스페이스 지정자를 사용합니다.
// -using 지시자 예: { using namespace std; cout << "Enter your id: "; }
// -네임스페이스 지정자 예: std::cout << "Enter your id: ";

// 2. 예외클래스.h: 예외클래스를 인라인으로 정의합니다.
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의합니다. 
// 예외클래스는 std::exception을 공개적으로 상속합니다. 
// private 멤버변수 std::string형
// public
// -생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기)
// -const get 접근함수: std::string형 멤버변수를 리턴

// 3. 클래스1.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경
