// 4. 클래스3.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경
#pragma once
#include "book.h"
namespace jingahyun2693303
{

    class eBook : public book
    {
        int rate;
        void testRate()//%:0~100
        {
            if(rate < 0 || rate > 100)
            throw myException{"Invalid ebook price rate\n"};
        }
    public:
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
