/ -생성자: 모든 멤버변수 초기화, 기본값 설정, 클래스1 생성자 호출, test멤버함수 호출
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
