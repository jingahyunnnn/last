// 4. 클래스3.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경
#pragma once
#include "book.h"
namespace jingahyun2693303
{
// 2. 예외클래스.h: 예외클래스를 인라인으로 정의합니다.
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의합니다. 
// 예외클래스는 std::exception을 공개적으로 상속합니다. 
// private 멤버변수 std::string형
    class eBook : public book
    {
        int rate;
        void testRate()//%:0~100
        {
            if(rate < 0 || rate > 100)
            throw myException{"Invalid ebook price rate\n"};
        }
    public:
// public
// -생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기)
// -const get 접근함수: std::string형 멤버변수를 리턴
        eBook(const std::string& t = "no title yet", int d = 1, int p = 0, int r = 80)
        :book{t,d,p}, rate{r}
        {
            testRate();
        }
        int getRate() const{return rate;}
        int getPrice() const override
        {
            return price * rate / 100;
        }
        void setRate(int r) 
        {
            rate = r; testRate();
            price *= double(rate)/100; 
        }
        void print(std::ostream& os = std::cout) const override
        {
            os << title << "(" ;
            os.width(4); os.fill('0');
            os << id << "): " << getPrice() << " won(eBook)\n";
        }
        friend std::ostream& operator<<(std::ostream& os, const eBook& e)
        {
            e.print(os);
            return os;
        }
        friend std::istream& operator>>(std::istream& is, eBook& e)
        {
            e.input(is);
            std::cout << "Enter eBook rate: ";
            is >> e.rate; e.testRate();
            return is;
        }
    };
}
