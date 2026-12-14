// 1. 본인이름학번의 네임스페이스
// -본인이름학번 네임스페이스예: 이름이 김프로이고 학번이 3727500일 경우 KimPro3727500
// using 지시자는 cpp파일에서는 영역 { block } 안에서 사용, 헤더파일엔 using 지시자는 사용하지 않고 네임스페이스 지정자를 사용합니다.
// -using 지시자 예: { using namespace std; cout << "Enter your id: "; }
// -네임스페이스 지정자 예: std::cout << "Enter your id: ";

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
            throw myException{"Invalid book id\n"};
    }
    void testPrice()//price: 0~50000 won
    {
        if (price < 0 || price > 50000)
            throw myException{"Invalid book price\n"};
    }

public:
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

public:
        //생성자
        bookPtr(const book& b = book{"bookTitle",1,10000}):bPtr{new book{b}}
        {
            std::cout << "constructor\n";
        }
        //소멸자
        ~bookPtr()
        {
            std::cout << "~destructor\n";
            delete bPtr;}
        //복사생성자
        bookPtr(const bookPtr& copy)
        {
            std::cout << "copy constructor\n";
            bPtr = copy.bPtr ? new book{*copy.bPtr} : nullptr;
        }
        bookPtr(bookPtr&& move) noexcept
        {
            std::cout << "move constructor\n";
            bPtr = move.bPtr;
            move.bPtr = nullptr;
        }
        //복사=연산자
        bookPtr& operator=(const bookPtr& copy)
        {
            if (this != &copy)
            {
                delete bPtr;
                bPtr = copy.bPtr ? new book{*copy.bPtr} : nullptr;
            }
            return *this;
        }
        bookPtr& operator=(bookPtr&& move) noexcept
        {
            if (this != &move)
            {
                delete bPtr;
                bPtr = move.bPtr ;
                move.bPtr = nullptr;
            }
            return *this;
        }
        void print() const 
        {
            if (bPtr)
                std::cout << *bPtr;
            else 
                std::cout << "no data (nullptr)\n";
            
        }
    };

생성자: 모든 멤버변수 초기화, 기본값 설정, 클래스1 생성자 호출, test멤버함수 호출
        eBook(const std::string& t = "no title yet", int d = 1, int p = 0, int r = 80)
        :book{t,d,p}, rate{r}
        {
            testRate();
            price *= double(rate)/100;
        }
// -접근함수들: 추가한 멤버 get, set함수
        int getRate() const{return rate;}
        void setRate(int r) {rate = r; testRate();
            std::cout << "in setRate():" << price << std:: endl;
            price *= double(rate)/100; }
// -print(재정의)
        void print(std::ostream& os = std::cout) const
        {
            os << title << "(" ;
            os.width(4); os.fill('0');
            os << id << "): " << price << " won(eBook)\n";
        }
// -출력연산자<<
        friend std::ostream& operator<<(std::ostream& os, const eBook& e)
        {
            e.print(os);
            return os;
        }
// -입력연산자>>
        friend std::istream& operator>>(std::istream& is, eBook& e)
        {
            e.input(is);
            std::cout << "Enter eBook rate: ";
            is >> e.rate; e.testRate();
            return is;
        }
    };
