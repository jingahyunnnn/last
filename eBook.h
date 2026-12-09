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

// -추가한 멤버의 조건이 맞지 않을 경우 프로그램 종료하는 test멤버함수
// public 멤버함수
// -생성자: 모든 멤버변수 초기화, 기본값 설정, 클래스1 생성자 호출, test멤버함수 호출
// -접근함수들: 추가한 멤버 get, set함수
// -print(재정의)
// -출력연산자<<
// -입력연산자>>

// 4. 클래스3io.txt: 클래스1의 데이터 1개를 넣어 텍스트파일을 만듭니다. 

// 5. main.cpp: 테스트
// 본인이름학번의 네임스페이스안에 parsing클래스3 함수를 정의하세요.
 
// -parsing클래스3 함수
// 리턴은 없고, iostream 객체를 참조전달 매개변수로 갖습니다. 
// iostream 객체에서 클래스3 멤버변수들 값을 읽습니다.  
// iostream 객체의 상태플래그를 리셋하고, iostream 객체의 맨 끝에서부터 쓰겠다고 설정합니다. (seekp 멤버함수를 이용)
// iostream 객체에 읽은 값을 써줍니다.