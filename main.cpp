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

eBook e1;
// 클래스3 객체1 생성, set함수로 원하는 값 넣기, print함수로 출력
    e1.setTitle("title1");
    e1.setID(1);
    e1.setPrice(10000);
    e1.setRate(70);
    e1.print();
// 원하는 값을 넣어 클래스3 객체2 생성, 출력연산자로 출력
    eBook e2{"title2", 2, 20000, 80};
    std::cout << e2;
// stringstream 객체를 선언합니다. 
    std::stringstream ss;
// string 객체를 선언, 4. 클래스3io.txt의 값으로 초기화합니다. // stringstream 객체에 string 객체를 써줍니다. 
    std::string s{"title txt\n100 10000 70\n"};
    ss << s;
// parsing클래스3 함수에 인자 stringstream 객체를 넣어 호출합니다.
    parsingEBook(ss);
// 표준스트림으로 stringstream 객체의 버퍼값을 출력합니다. 
    std::cout << ss.str();
    
// fstream 객체를 선언하고 4. 클래스3io.txt 파일을 연결시킵니다. 
    std::fstream fs{"eBookio.txt"};
    if (!fs)
    {
        std::cout << "file input fail\n";
        std::exit(1);
    }
// 파일을 잘 읽었는지 체크를 해 준 후 parsing클래스3 함수에 인자로 fstream 객체를 넣어 호출합니다.  
    parsingEBook(fs);
    return 0;
}

/ -readWrite클래스1DataFile 함수
// 리턴은 없고, 매개변수는 std::ifstream&형과 std::ofstream&형 2개입니다. 
    void readWriteBookDataFile(std::ifstream& fin, std::ofstream& fout)
    {//fin: std::cin, fout: std::cout
// 클래스1형 std::vector를 선언합니다. 
        std::vector<book> v;
        std::streambuf* origBuf{std::cout.rdbuf()};
        std::cout.rdbuf(nullptr);
        while (!fin.eof())
        {
// 입력파일스트림객체에서 데이터를 파일 끝까지 읽어서 클래스1형 std::vector에 값을 넣습니다. 
//(push_back 이용) 이때, std::cout.rdbuf()함수를 이용해 표준스트림으로 값을 읽을때 "Enter ... "등을 출력되지 않게 합니다.  
            book b;fin >> b;
            v.push_back(b);
        }
// 출력파일스트림객체에 클래스형 std::vector를 출력합니다. 
        std::cout.rdbuf(origBuf);

        for (const auto& vi : v)
        {
            fout << vi;
        }
    }
}


int main()
{
    using namespace jingahyun2693303;
// 입력파일스트림객체를 선언하고 3의 텍스트파일을 열고 파일이 잘 열렸는지 확인합니다. 
    std::ifstream fin{"bookData.txt"};
    if (fin.fail())
    {
        std::cout << "Input file opening failed.\n";
        std::exit(1);
    }
// 출력파일스트림객체를 선언하고 파일명을 표준스트림으로 입력받고, 파일이 잘 열리는지 확인합니다.     
    std::ofstream fout{"out.txt"};
    if (fout.fail())
    {
        std::cout << "Output file opening failed.\n";
        std::exit(1);
    }
// readWrite클래스1DataFile 함수에 인자로 입력파일스트림객체와 출력파일스트림객체를 넣고 호출합니다.
    readWriteBookDataFile(fin, fout);
// 입출력파일스트림객체와 파일의 연결을 끊어줍니다 (파일을 닫아줍니다). 
    fin.close();
    fout.close();

 클래스1DynamicArray형 객체1,2,3 선언
    bookDynamicArray a1{3},a2,a3;
// 클래스1DynamicArray형 객체1을 원하는 값으로 초기화 ([]연산자 이용), 클래스1DynamicArray형 객체1에서 printAll함수를 호출
    a1[0] = book{"title1", 1, 10000};
    a1[1] = book{"title2", 2, 20000};
    a1[2] = book{"title3", 3, 30000};
    std::cout << "a1:\n"; a1.printAll();
// 클래스1DynamicArray형 객체2에 클래스1DynamicArray형 객체1을 복사 할당, 클래스1DynamicArray형 객체2에서 printAll함수를 호출
    a2 = a1;
    std::cout << "a2:\n"; a2.printAll();
// 클래스1DynamicArray형 객체3에 클래스1DynamicArray형 객체2를 이동 할당, 클래스1DynamicArray형 객체2에서 printAll함수를 호출
    a3 = std::move(a2);
    std::cout << "a2:\n"; a2.printAll();
// 클래스1DynamicArray형 std::vector 선언, printVector클래스1DynamicArray 함수 호출
    std::vector<bookDynamicArray> v; printVectorbookDynamicArray(v);
// 클래스1DynamicArray형 std::vector에 push_back()으로 클래스1DynamicArray형 객체1 복사 후, printVector클래스1DynamicArray 함수 호출
    v.push_back(a1);printVectorbookDynamicArray(v);
// 클래스1DynamicArray형 std::vector에 push_back()으로 클래스1DynamicArray형 객체1 이동 후, printVector클래스1DynamicArray 함수 호출
    v.push_back(std::move(a1));printVectorbookDynamicArray(v);
// 클래스1DynamicArray형 객체1에서 printAll함수를 호출
    a1.printAll();

jingahyun2693303;
// 원하는 값으로 클래스1Ptr형 객체1 생성, 출력
    bookPtr bp1;
// 클래스1Ptr형 객체1 값으로 클래스1Ptr형 객체2 생성, 출력 
    bookPtr bp2{bp1};//copy constructor
// 클래스1Ptr형 객체2를 이동시켜 클래스1Ptr형 객체3 생성, 객체2와 객체3 출력
    bookPtr bp3{std::move(bp2)};//move construtor
// 클래스1Ptr형 객체2에 클래스1Ptr형 객체3을 이동시켜 할당
    bp2 = std::move(bp3);
// 클래스1Ptr형 객체3에 객체2를 복사할당
    bp3 = bp2;
    bookPtr* bp{new bookPtr};
    //delete bp;

//클래스1Ptr형을 가리키는 unique_ptr 객체1을 선언
    std::unique_ptr<bookPtr> up1;

//클래스1Ptr형을 가리키는 unique_ptr 객체2를 선언하면서 원하는 값으로 초기화 (make_unique 사용)
    auto up2{std::make_unique<bookPtr>(book{"title", 1, 10000})};

//unique_ptr 객체1에 unique_ptr 객체2를 이동, unique_ptr 객체1이 가리키는 값을 출력
    up1 = std::move(up2);
    up1->print();

//클래스1Ptr형을 가리키는 shared_ptr 객체1을 선언하면서, 원하는 값으로 초기화
    auto sp1{std::make_shared<bookPtr>(book{"shared", 2, 20000})};
//클래스1Ptr형을 가리키는 shared_ptr 객체2를 선언하면서 shared_ptr 객체1로 초기화
    std::shared_ptr<bookPtr> sp2{sp1};

//shared_ptr 객체1에서 use_count 멤버함수 호출한 값을 출력
    std::cout << sp1.use_count() << " " << sp2.use_count() << std::endl;

//클래스1Ptr형을 가리키는 weak_ptr 객체1을 선언하면서 shared_ptr 객체1로 초기화
    std::cout << sp1.use_count() << " " << sp2.use_count() << std::
    std::weak_ptr<bookPtr> wp1{sp1};
    
//weak_ptr 객체1에서 expired 멤버함수를 호출하여 expired가 아니면 (메모리가 있으면)
    if (!wp1.expired()) sp1 = wp1.lock();
//weak_ptr 객체1에서 lock 멤버함수를 호출한 값을 shared_ptr 객체1에 할당 
//shared_ptr 객체2에서 use_count 멤버함수 호출한 값을 출력
    std::cout << sp1.use_count() << " " << sp2.use_count() << std::endl;
    delete bp;
        return 0;
    }
