// 5. main.cpp: 테스트파일 
#include "eBook.h"

int main()
{
    using namespace jingahyun2693303;
// -try구문안에 객체를 입력받고, 출력하는 테스트를 해보기 
    try
    {
        eBook b{"title1", 1, 10000, -20};
    }
// -catch구문에서는 예외클래스를 잡습니다. 
    catch(const myException& e)
    {
// cerr을 이용해 메시지를 터미널로 출력합니다. 
        std::cerr << e.getMessage();
    }

    return 0;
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

// 4. 클래스3.h: 지난 실습에서 만든 클래스에 다음을 변경
// std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경
