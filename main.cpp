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

-slicing problem
    //클래스3 객체를 원하는 값으로 초기화하여 선언한 후 print함수 호출
    //클래스1 객체를 클래스3 객체로 초기화하여 선언한 후 print함수 호출
    eBook e{"Programming", 1, 30000, 80}; e.print();
    book b{e}; b.print();
    std::cout << std::endl;

    //-slicing problem defeated (pointer)
    //클래스3 객체를 가리키는 포인터변수 선언한 후 print함수 호출
    //클래스1을 가리키는 포인터변수를 선언, 클래스3 객체를 가리키는 포인터변수를 할당 후 print함수 호출
    eBook* ePtr{&e}; ePtr->print();
    book* bPtr{ePtr}; bPtr->print();
    std::cout << std::endl;

    //-slicing problem defeated (dynamic)
    //클래스1을 가리키는 포인터변수를 선언, 클래스3으로 동적할당, print함수 호출, 
    // 동적할당 해제
    book* dbPtr{ new eBook{"Engineering", 2, 20000, 90} }; dbPtr->print();//dynamicbookPtr
    std::cout << std::endl;

    //-slicing problem defeated (smart pointer)
    //스마트포인터로도 테스트
    std::unique_ptr<book> up{std::make_unique<eBook>("C++", 3, 30000, 70)}; up->print();
    std::cout << std::endl;

    //std::vector로도 테스트
    //클래스1 객체형 std::vector를 선언하고 첫번째에는 클래스1형, 
    //두번째에는 클래스3형을 넣어준 후 각각 print함수 호출
    //포인터변수, 동적할당, 스마트포인터
    std::vector<book*> v1;
    v1.push_back(ePtr);
    v1.push_back(bPtr); 
    v1.push_back(dbPtr); 
    for (const auto& vi : v1) vi->print();
    std::cout << std::endl;
    delete dbPtr;

    std::vector<std::unique_ptr<book>> v2;
    v2.push_back(std::move(up));//move!
    for (const auto& vi : v2) vi->print();

    return 0;
