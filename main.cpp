#include "eBook.h"

int main()
{
    using namespace jingahyun2693303;

    try
    {
        eBook b{"title1", 1, 10000, -20};
    }
    catch(const myException& e)
    {
        std::cerr << e.getMessage();
    }

    return 0;
}