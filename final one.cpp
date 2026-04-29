#include<bits/stdc++.h>
#include<conio.h>
using namespace std;

// ==================== Global constant definition 全局常量定义 ====================
const int N=1e6+10;       // Universal large array size 通用大数组大小
const int BN=1e3+10;      // Buffer size 缓冲区大小
const int SN=26;          // Size of the alphabet 字母表大小
int lag=-100;             // Language label: 2-Chinese and 1-English 语言标记: 2-中文 1-英文

// ==================== Global variable declaration 全局变量声明 ====================
string ss[BN];            // Store the input string array 存储输入的字符串数组
#define SHOW_PLAINTEXT_KEY 5 // Ctrl+E ASCII value Ctrl+E的ASCII码值

// Caesar Decryption result score structure 凯撒解密结果评分结构体
struct point{
    int kfn;              // Score 得分
    int number;           // Key value 密钥值
}kf[30];

// ==================== Language model configuration 语言模型配置 ====================
struct LanguageModel {
    map<char, double> letter_freq;    // Single-letter frequency 单字母频率
    map<string, double> bigram_freq;  // Frequency of double letter combinations 双字母组合频率
    map<string, double> common_words; // Common words 常见单词
    double avg_word_length;           // Average word length 平均单词长度
};

// ==================== English language model data 英文语言模型数据 ====================
const LanguageModel ENGLISH_MODEL = {
    // Single-letter frequency (percentage) 单字母频率（百分比）
    {{'E', 12.70}, {'T', 9.10}, {'A', 8.20}, {'O', 7.50}, {'I', 6.97},
     {'N', 6.75}, {'S', 6.33}, {'H', 6.09}, {'R', 5.99}, {'D', 4.25},
     {'L', 4.03}, {'C', 2.78}, {'U', 2.76}, {'M', 2.41}, {'W', 2.36},
     {'F', 2.23}, {'G', 2.02}, {'Y', 1.97}, {'P', 1.93}, {'B', 1.49},
     {'V', 0.98}, {'K', 0.77}, {'J', 0.15}, {'X', 0.15}, {'Q', 0.10},
     {'Z', 0.07}},
    
    // Common two-letter combinations (relative frequency) 常见双字母组合（相对频率）
    {{"TH", 1.52}, {"HE", 1.28}, {"IN", 0.94}, {"ER", 0.94}, {"AN", 0.82},
     {"RE", 0.68}, {"ND", 0.63}, {"AT", 0.59}, {"ON", 0.57}, {"NT", 0.56}},
    
    // Common words (frequency per million words) 常见单词（每百万词中出现次数）
    {{"THE", 80000}, {"AND", 40000}, {"ING", 30000}, {"HER", 12000}, 
     {"HAT", 9000}, {"HIS", 9000}, {"THAT", 8000}},
    
    // Average word length 平均单词长度
    4.7
};

// ==================== Text analysis tools 文本分析工具 ====================
struct TextAnalysis {
    map<char, int> letter_counts;    // Count the letters 字母计数
    map<string, int> bigram_counts;  // Count the double letter combinations 双字母组合计数
    vector<string> words;            // List of words 单词列表
    int total_letters=0;             // Total letters 总字母数
    int total_words=0;               // Total words 总单词数
};

// ==================== Math utility functions 数学工具函数 ====================
// Fast exponentiation algorithm (base^power mod mod) 快速幂算法
long long fast_pow(long long base, long long power, long long mod)
{
    long long result=1;
    base = base % mod;  // Ensure base is within mod 确保base在mod范围内
    while(power>0)
    {
        if(power%2==1) result=(result*base)%mod;
        base=(base*base)%mod;
        power=power/2;
    }
    return result;
}

// Prime number check 素数检测
bool is_prime(long long n)
{
    if (n<=1) return false;
    if (n==2) return true;
    if (n%2==0) return false;
    for(long long i=3;i*i<=n;i+=2) if(n%i==0) return false;
    return true;
}

// Greatest common divisor 最大公约数
long long gcd(long long a, long long b)
{
    while(b!=0)
    {
        long long temp=b;
        b=a%b;
        a=temp;
    }
    return a;
}

// Extended Euclidean algorithm 扩展欧几里得算法
long long extended_gcd(long long a, long long b, long long &x, long long &y)
{
    if(b==0)
    {
        x=1;
        y=0;
        return a;
    }
    long long x1,y1;
    long long d=extended_gcd(b, a%b,x1,y1);
    x=y1;
    y=x1-y1*(a/b);
    return d;
}

// ==================== Improved RSA encryption system 改进的RSA加密系统 ====================
struct RSA {
    long long p,q,n,phi,e,d;
    
    // Initialize RSA parameters 初始化RSA参数
    void init()
    {
        // Ensure primes are large enough (at least 4 digits) 确保素数足够大（至少4位数）
        while(!is_prime(p) || p < 1000)
        {
            if(lag==2) cout<<"p不是素数或太小(至少需要4位数)，请重新输入p:";
            else cout<<"p is not prime or too small (min 4 digits), re-enter p:";
            cin>>p;
        }
        while(!is_prime(q)||q==p || q < 1000)
        {
            if(lag==2) cout<<"q不是素数或与p相同或太小(至少需要4位数)，请重新输入q:";
            else cout<<"q is not prime or same as p or too small (min 4 digits), re-enter q:";
            cin>>q;
        }
        
        // Calculate RSA parameters 计算RSA参数
        n=p*q;
        phi=(p-1)*(q-1);
        
        // Choose e (typically 65537 is a good choice) 选择e（通常65537是个好选择）
        e = 65537;
        while(gcd(e, phi)!=1 && e < phi) {
            e++;
        }
        
        // If 65537 doesn't work, try smaller odd numbers 如果65537不行，尝试更小的奇数
        if(e >= phi) {
            e = 3;
            while(gcd(e, phi)!=1 && e < phi) {
                e += 2;
            }
        }
        
        // Calculate private key d 计算私钥d
        long long x,y;
        extended_gcd(e,phi,x,y);
        d=(x%phi+phi)%phi;
        
        if(lag==2)
        {
            cout<<"\nRSA参数生成完成！"<<endl;
            cout<<"公钥(e,n):("<<e<<","<<n<<")"<<endl;
            cout<<"私钥(d,n):("<<d<<","<<n<<")"<<endl;
            cout<<"注意: n必须大于256才能加密ASCII字符"<<endl;
        }
        else
        {
            cout<<"\nRSA parameters generated!"<<endl;
            cout<<"Public key(e,n):("<<e<<","<<n<<")"<<endl;
            cout<<"Private key(d,n):("<<d<<","<<n<<")"<<endl;
            cout<<"Note: n must be > 256 to encrypt ASCII characters"<<endl;
        }
    }
    
    // Encryption function 加密函数
    long long encrypt(long long m) { 
        if(m >= n) {
            cerr << "Error: Message too large for modulus" << endl;
            return -1;
        }
        return fast_pow(m, e, n); 
    }
    
    // Decryption function 解密函数
    long long decrypt(long long c) { 
        if(c >= n) {
            cerr << "Error: Ciphertext too large for modulus" << endl;
            return -1;
        }
        return fast_pow(c, d, n); 
    }
};

// ==================== Text analysis functions 文本分析函数 ====================
// Analyze text features like letter frequency, bigrams, etc. 分析文本的字母频率、双字母组合等特征
TextAnalysis analyzeText(const string& text)
{
    TextAnalysis result;
    string current_word;
    
    // Process each character in text 遍历文本中的每个字符
    for(size_t i=0;i<text.size();i++)
    {
        char c=toupper(text[i]);  // Convert to uppercase 转换为大写
        
        // If alphabetic character 如果是字母
        if(isalpha(c))
        {
            // Count letter frequency 统计字母频率
            result.letter_counts[c]++;
            result.total_letters++;
            current_word+=c;
            
            // Count bigrams 统计双字母组合
            if(i>0&&isalpha(text[i-1]))
            {
                string bigram=string(1,toupper(text[i-1]))+c;
                result.bigram_counts[bigram]++;
            }
        }
        // If non-alphabetic but current word exists, complete the word
        // 如果不是字母但当前单词不为空，完成当前单词
        else if(!current_word.empty())
        {
            result.words.push_back(current_word);
            current_word.clear();
        }
    }
    
    // Add last word if exists 添加最后一个单词（如果有）
    if(!current_word.empty()) result.words.push_back(current_word);
    result.total_words=result.words.size();
    
    return result;
}

// ==================== Statistical test functions 统计检验函数 ====================
// Calculate chi-squared statistic (compare observed vs expected) 计算卡方统计量（比较观察值和期望值）
double calculateChiSquared(const TextAnalysis& analysis,const LanguageModel& model)
{
    double chi_squared=0.0;
    
    // Calculate chi-squared for each letter 对每个字母计算卡方值
    for(char c='A';c<='Z';c++)
    {
        double observed=0.0;
        if(analysis.letter_counts.count(c)) observed=analysis.letter_counts.at(c);
        double expected=model.letter_freq.at(c)*analysis.total_letters/100.0;
        if(expected>0) chi_squared+=pow(observed-expected,2)/expected;
    }
    
    return chi_squared;
}

// Calculate bigram score 计算双字母组合得分
double calculateBigramScore(const TextAnalysis& analysis,const LanguageModel& model)
{
    double score=0.0;
    int matched_bigrams=0;
    
    // Calculate matching bigram scores 计算匹配的双字母组合得分
    for(const auto& bigram : model.bigram_freq)
    {
        if(analysis.bigram_counts.count(bigram.first))
        {
            score+=bigram.second*analysis.bigram_counts.at(bigram.first);
            matched_bigrams++;
        }
    }
    
    // Normalize score 归一化得分
    if(matched_bigrams>0) score/=matched_bigrams;
    return score;
}

// Calculate common word score 计算常见单词得分
double calculateWordScore(const TextAnalysis& analysis,const LanguageModel& model)
{
    double score=0.0;
    int matched_words=0;
    
    // Calculate matching common word scores 计算匹配的常见单词得分
    for(const string& word : analysis.words)
    {
        if(model.common_words.count(word))
        {
            score+=model.common_words.at(word);
            matched_words++;
        }
    }
    
    // Normalize score 归一化得分
    if(matched_words>0) score/=matched_words;
    return score;
}

// ==================== Dynamic threshold calculation 动态阈值计算 ====================
struct DetectionThresholds {
    double chi_squared;  // Chi-squared test threshold 卡方检验阈值
    double bigram;       // Bigram score threshold 双字母组合得分阈值
    double word;         // Word score threshold 单词得分阈值
};

// Calculate dynamic thresholds based on text length 根据文本长度计算动态阈值
DetectionThresholds calculateDynamicThresholds(const TextAnalysis& analysis)
{
    DetectionThresholds thresholds;
    
    // Adjustment factor based on text length 基于文本长度的调整因子
    double length_factor=min(1.0,max(0.0,(analysis.total_letters-20.0)/100.0));
    
    // Set thresholds 设置各个阈值
    thresholds.chi_squared=150.0-100.0*length_factor;  // Lower threshold for longer texts 文本越长，阈值越低
    thresholds.bigram=0.3+0.5*length_factor;           // Higher threshold for longer texts 文本越长，阈值越高
    thresholds.word=5000.0+5000.0*length_factor;       // Higher threshold for longer texts 文本越长，阈值越高
    
    return thresholds;
}

// ==================== English detection function 英文检测函数 ====================
// Determine if text is English 判断文本是否为英文
bool isEnglishText(const string& text,bool debug=false)
{
    // Analyze text features 分析文本特征
    TextAnalysis analysis=analyzeText(text);
    
    // Calculate metrics 计算各项指标
    double chi_squared=calculateChiSquared(analysis,ENGLISH_MODEL);
    double bigram_score=calculateBigramScore(analysis,ENGLISH_MODEL);
    double word_score=calculateWordScore(analysis,ENGLISH_MODEL); 
    
    // Get dynamic thresholds 获取动态阈值
    DetectionThresholds thresholds = calculateDynamicThresholds(analysis);
    
    // Perform tests 进行各项测试
    bool chi_test=chi_squared<thresholds.chi_squared;
    bool bigram_test=bigram_score>thresholds.bigram;
    bool word_test=word_score>thresholds.word;
    
    // Considered English if passes 2 or more tests 通过两项或以上测试则认为是英文
    int passed_tests=chi_test+bigram_test+word_test;
    return passed_tests>=2;
}

// ==================== Helper functions 辅助函数 ====================
// Comparison function (for sorting) 比较函数（用于排序）
bool my_cmp(point a,point b)
{
    return a.kfn>b.kfn;
}

// Caesar decryption function 凯撒解密函数
string decrypt(const string& s, int x)
{
    string res;
    for(int i=0;i<s.length();i++)
    {
        if(s[i]==' ') res+=" ";
        else if(s[i]>=65&&s[i]<=90)  // Uppercase letters 大写字母
        {
            if(s[i]-x<65) res+=char(s[i]-x+26);
            else res+=char(s[i]-x);
        }
        else if(s[i]>=97&&s[i]<=122) // Lowercase letters 小写字母
        {
            if(s[i]-x<97) res+=char(s[i]-x+26);
            else res+=char(s[i]-x);
        }
        else if(s[i]=='+') res+='?';  // Special character handling 特殊字符处理
        else res+=char(s[i]-x);       // Other characters 其他字符
    }
    return res;
}

// Password input with hidden characters 隐藏字符的密码输入
string getPassword()
{
    char c;
    string pass;
    bool showPlaintext = false; // Whether to show plaintext flag 是否显示明文标志
    
    if(lag==2) cout<<"请输入：";
    else cout<<"Please enter: ";
    
    while((c = getch()) != '\r') { // Enter key ends input 回车键结束输入
        if(c == 8) { // Handle backspace 处理退格键
            if(!pass.empty()) {
                pass.erase(pass.end() - 1);
                cout << "\b \b"; // Backspace and clear asterisk 回退并清除星号
            }
        }
        else if(c == SHOW_PLAINTEXT_KEY) { // Toggle display mode with Ctrl+E 按下Ctrl+E切换显示模式
            showPlaintext = !showPlaintext;
            // Redraw current password 重绘当前输入的密码
            if(lag==2) cout<<"\r请输入：";
    		else cout<<"\rPlease enter: ";
            for(size_t i = 0; i < pass.length(); i++) {
                cout << (showPlaintext ? pass[i] : '*');
            }
        }
        else {
            pass += c;
            cout << (showPlaintext ? c : '*');
        }
    }
    
    cout << endl; // Newline after input 输入完成后换行
    return pass;
}

// Convert string to long long safely 安全地将字符串转换为long long
long long stringToLongLong(const string& s) {
    long long result = 0;
    for (char c : s) {
        if (c < '0' || c > '9') {
            return -1; // Invalid character 无效字符
        }
        result = result * 10 + (c - '0');
        if (result < 0) {
            return -1; // Overflow 溢出
        }
    }
    return result;
}

// ==================== Main function 主函数 ====================
int main()
{
    // Set language option 设置语言选项
    printf("English or Chinese ?\n");
    string temp;
    getline(cin,temp);
    if(temp=="E"||temp=="English"||temp=="En"||temp=="Eng"||temp=="England") lag=1;
    else if(temp=="C"||temp=="Ch"||temp=="Chi"||temp=="Chinese")   lag=2;
    else
    {
        printf("I   H A T E   Y O U    !");
        return 0;
    }
    system("cls"); 
    
    // Display main menu 显示主菜单
    if(lag==2)
    {
        printf("\n//  密 码 机 //\n");
        printf("1.加密(eazy)\n");
        printf("2.解密(eazy)\n");
        printf("3.破解(eazy,basic)\n");
        printf("4.RSA密码机(crazy,magical)\n");
        printf("Tips:\n     记得将需要进行操作的文件放在D:\\secret目录下并命名为in.txt\n");
    }
    else if(lag==1)
    {
        printf("\n// cipher machine //\n");
        printf("1.encryption(eazy)\n");
        printf("2.deciphering(eazy)\n");
        printf("3.crack(eazy,basic)\n");
        printf("4.RSA cipher machine (crazy, magical)\n"); 
        printf("Tips:\n     Remember to put the file you want to operate on in the D:\\secret directory and name it in.txt\n");
    }
    
    // Get user choice 获取用户选择
    int T;
    cin>>T;
    
    // Handle encryption option 处理加密选项
    if(T==1)
    {
        int x;
        if(lag==2) printf("\n您希望的数字密钥是？(要求大于0小于26)\n\n");
        if(lag==1) printf("\nWhat number key do you want? (must be greater than 0 and less than 26)\n");
        string aaa;
        aaa=getPassword();
        if(aaa[1]>='0'&&aaa[1]<='9') x=(aaa[0]-'0')*10+(aaa[1]-'0');
        else x=aaa[0]-'0';
        
        // Open input/output files 打开输入输出文件
        freopen("D:\\secret\\in.txt","r",stdin);
        freopen("D:\\secret\\out.txt","w",stdout);
        
        string s;
        while(getline(cin,s))
        {
            // Perform Caesar encryption on each line 对每行进行凯撒加密
            for(int i=0;i<s.length();i++)
            {
                if(s[i]==' ') printf(" ");
                else if(s[i]>=65&&s[i]<=90)  // Uppercase letters 大写字母
                {
                    if(s[i]+x>90) printf("%c",s[i]+x-26);
                    else printf("%c",s[i]+x);
                }
                else if(s[i]>=97&&s[i]<=122) // Lowercase letters 小写字母
                {
                    if(s[i]+x>122) printf("%c",s[i]+x-26);
                    else printf("%c",s[i]+x);
                }
                else if(s[i]=='?') printf("+");  // Special character handling 特殊字符处理
                else printf("%c",s[i]+x);       // Other characters 其他字符
            }
            printf("\n");
        }
        
        // Restore standard input/output 恢复标准输入输出
        freopen("CON","r",stdin);
        freopen("CON","w",stdout);
        
        if(lag==1) printf("Finished!");
        else if(lag==2) printf("呀哈哈！完成了！");
    }
    // Handle decryption option 处理解密选项
    else if(T==2)
    {
        int x;
        if(lag==2) printf("\n您的数字密钥是？\n");
        else if(lag==1) printf("\nWhat is your digital key?\n");
        string aaa;
        aaa=getPassword();
        if(aaa[1]>='0'&&aaa[1]<='9') x=(aaa[0]-'0')*10+(aaa[1]-'0');
        else x=aaa[0]-'0';
        
        // Open input/output files 打开输入输出文件
        freopen("D:\\secret\\in.txt","r",stdin);
        freopen("D:\\secret\\out.txt","w",stdout);
        
        string s;
        while(getline(cin,s))
        {
            // Perform Caesar decryption on each line 对每行进行凯撒解密
            for(int i=0;i<s.length();i++)
            {
                if(s[i]==' ') printf(" ");
                else if(s[i]>=65&&s[i]<=90)  // Uppercase letters 大写字母
                {
                    if(s[i]-x<65) printf("%c",s[i]-x+26);
                    else printf("%c",s[i]-x);
                }
                else if(s[i]>=97&&s[i]<=122) // Lowercase letters 小写字母
                {
                    if(s[i]-x<97) printf("%c",s[i]-x+26);
                    else printf("%c",s[i]-x);
                }
                else if(s[i]=='+') printf("?");  // Special character handling 特殊字符处理
                else printf("%c",s[i]-x);       // Other characters 其他字符
            }
            printf("\n");
        }
        
        // Restore standard input/output 恢复标准输入输出
        freopen("CON","r",stdin);
        freopen("CON","w",stdout);
        
        if(lag==1) printf("Finished!");
        else if(lag==2) printf("呀哈哈！完成了！");
    }
    // Handle cracking option 处理破解选项
    else if(T==3)
    {
        // Read input file 读取输入文件
        freopen("D:\\secret\\in.txt","r",stdin);
        int p1=0;
        while(getline(cin,ss[++p1])) ;
        
        // Initialize key scoring array 初始化密钥评分数组
        for(int i=0;i<26;i++) 
        {
            kf[i].number=i;
            kf[i].kfn=0;
        }
        
        // Try all possible Caesar keys (0-25) 尝试所有可能的凯撒密钥(0-25)
        for(int x=0;x<=25;x++)
        {
            int sum=0;
            // Decrypt and score each line 对每行解密并评分
            for(int i=1;i<=p1;i++)
            {
                string decrypted=decrypt(ss[i],x);
                sum+=isEnglishText(decrypted,false);
            }
            kf[x].kfn=sum;
        }
        
        // Sort keys by score 按得分排序密钥
        sort(kf,kf+26,my_cmp);
        
        // Output top 5 most likely decryption results 输出最有可能的5个解密结果
        freopen("D:\\secret\\out.txt","w",stdout);
        if(lag==1) printf("The five strings that are most likely to be the correct answer:\n\n");
        else if(lag==2) printf("最有可能是正解的五个字符串:\n\n");
        
        for(int i=0;i<5;i++)
        {
            if(lag==1) printf("Key %d (Score: %d):\n",kf[i].number,kf[i].kfn);
            else if(lag==2) printf("密钥 %d (得分: %d):\n",kf[i].number,kf[i].kfn);
            
            for(int j=1;j<=p1;j++)
            {
                cout<<decrypt(ss[j],kf[i].number)<<endl;
            }
            printf("\n");
        }
        
        // Restore standard input/output 恢复标准输入输出
        freopen("CON","r",stdin);
        freopen("CON","w",stdout);
        
        if(lag==1) printf("Finished!");
        else if(lag==2) printf("呀哈哈！完成了！");
    }
    // Handle RSA option 处理RSA选项
    else if(T==4)
    {
        system("cls"); 
        
        // Display RSA menu 显示RSA菜单
        if(lag==2)
        {
            cout<<"\n// RSA加密系统 //\n";
            cout<<"1.生成密钥对\n";
            cout<<"2.加密文件\n";
            cout<<"3.解密文件\n";
            cout<<"Tips:\n     记得将需要进行操作的文件放在D:\\secret目录下并命名为in.txt\n";
        }
        else
        {
            cout<<"\n// RSA Encryption System //\n";
            cout<<"1.Generate key pair\n";
            cout<<"2.Encrypt file\n";
            cout<<"3.Decrypt file\n";
            cout<<"Tips:\n     Remember to put the file you want to operate on in the D:\\secret directory and name it in.txt\n";
        }
        
        cin>>T;
        cin.ignore();
        RSA rsa;
        
        // Generate RSA key pair 生成RSA密钥对
        if(T==1)
        {
            if(lag==2)
            {
                cout<<"请输入两个不同的质数p和q（建议选择1000以上的质数）:\n";
                cout<<"p:";
            }
            else
            {
                cout<<"Enter two distinct primes p and q (recommend above 1000):\n";
                cout<<"p:";
            }
            cin>>rsa.p;
            
            if(lag==2) cout<<"q:";
            else cout<<"q:";
            cin>>rsa.q;
            
            // Initialize RSA parameters 初始化RSA参数
            rsa.init();
            
            // Save key pair to file 保存密钥对到文件
            ofstream outFile("D:\\secret\\rsa_keys.txt");
            if(lag==2) {
                outFile<<"公钥(e,n):("<<rsa.e<<","<<rsa.n<<")"<<endl;
                outFile<<"私钥(d,n):("<<rsa.d<<","<<rsa.n<<")"<<endl;
            }
            else {
                outFile<<"Public key(e,n):("<<rsa.e<<","<<rsa.n<<")"<<endl;
                outFile<<"Private key(d,n):("<<rsa.d<<","<<rsa.n<<")"<<endl; 
            }
            outFile.close();
            
            if(lag==2) cout<<"密钥对已保存到rsa_keys.txt文件"<<endl;
            else cout<<"Key pair saved to rsa_keys.txt"<<endl;
        }
        // Encrypt or decrypt file 加密或解密文件
        else if(T==2||T==3)
        {
            long long key,n;
            if(lag==2) cout<<"请输入密钥（加密用公钥e，解密用私钥d）:\n";
            else cout<<"Enter key (use public key e for encryption,private key d for decryption):";
            string aaa;
            aaa=getPassword();
            key = stringToLongLong(aaa);
            if(key == -1) {
                if(lag==2) cout << "无效的密钥输入!" << endl;
                else cout << "Invalid key input!" << endl;
                return 1;
            }
            
            if(lag==2) cout<<"请输入n:";
            else cout<<"Enter n:";
            aaa=getPassword();
            n = stringToLongLong(aaa);
            if(n == -1) {
                if(lag==2) cout << "无效的n输入!" << endl;
                else cout << "Invalid n input!" << endl;
                return 1;
            }
            
            // Open input/output files 打开输入输出文件
            ifstream inFile("D:\\secret\\in.txt");
            ofstream outFile("D:\\secret\\out.txt");
            char ch;
            
            // Encrypt file 加密文件
            if(T == 2)
            {
                while(inFile.get(ch))
                {
                    long long m=static_cast<long long>(ch);
                    if(m>=n)
                    {
                        if(lag==2) cerr<<"错误：字符值太大，请增大n"<<endl;
                        else cerr<<"Error: character value too large, please increase n"<<endl;
                        return 1;
                    }
                    long long c=fast_pow(m,key,n);
                    outFile<<c<<" ";
                }
            }
            // Decrypt file 解密文件
            else
            {
                long long c;
                while(inFile >> c)
                {
                    if(c >= n) {
                        if(lag==2) cerr<<"错误：密文值太大，无效的输入"<<endl;
                        else cerr<<"Error: ciphertext value too large, invalid input"<<endl;
                        return 1;
                    }
                    long long m=fast_pow(c,key,n);
                    outFile<<static_cast<char>(m);
                }
            }
            
            inFile.close();
            outFile.close();
            
            if(lag==2)
            {
                if(T==2) cout<<"加密完成！结果已保存到out.txt\n"<<endl;
                else cout<<"解密完成！结果已保存到out.txt\n"<<endl;
            }
            else
            {
                if(T==2) cout<<"Encryption complete! Result saved to out.txt"<<endl;
                else cout<<"Decryption complete! Result saved to out.txt"<<endl;
            }
        }
        else
        {
            cout<<"WHAT ARE YOU DOING?";
            return 0;
        }
        
        if(lag==1) cout<<"Finished!";
        else if(lag==2) cout<<"呀哈哈！完成了！";
    }                                                                                                                                                              
    else
    {                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        printf("W H A T   A R E   Y O U   D O I N G   ?");                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
        return 0;                                                                                                   
    }                                                                                                
    return 0;                                                                                            
}
