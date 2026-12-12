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
