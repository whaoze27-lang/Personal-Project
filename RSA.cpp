#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
int lag = -100; // 2中文 1英文
long long fast_pow(long long base, long long power, long long mod)
{
    long long result=1;
    while(power>0)
	{
        if(power%2==1) result=(result*base)%mod;
        base=(base*base)%mod;
        power=power/2;
    }
    return result;
}
bool is_prime(long long n)
{
    if (n<=1) return false;
    if (n==2) return true;
    if (n%2==0) return false;
    for(long long i=3;i*i<=n;i+=2) if(n%i==0) return false;
    return true;
}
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
struct RSA {
    long long p,q,n,phi,e,d;
    void init()
	{
        while(!is_prime(p))
		{
            if(lag==2) cout<<"p不是素数，请重新输入p:";
            else cout<<"p is not prime, re-enter p:";
            cin>>p;
        }
        while(!is_prime(q)||q==p)
		{
            if(lag==2) cout<<"q不是素数或与p相同，请重新输入q:";
            else cout<<"q is not prime or same as p, re-enter q:";
            cin>>q;
        }
        n=p*q;
        phi=(p-1)*(q-1);
        for(e=2;e<phi;e++) if(gcd(e, phi)==1) break;
        long long x,y;
        extended_gcd(e,phi,x,y);
        d=(x%phi+phi)%phi;
        if(lag==2)
		{
            cout<<"\nRSA参数生成完成！"<<endl;
            cout<<"公钥(e,n):("<<e<<","<<n<<")"<<endl;
            cout<<"私钥(d,n):("<<d<<","<<n<<")"<<endl;
        }
		else
		{
            cout<<"\nRSA parameters generated!"<<endl;
            cout<<"Public key(e,n):("<<e<<","<<n<<")"<<endl;
            cout<<"Private key(d,n):("<<d<<","<<n<<")"<<endl;
        }
    }
    long long encrypt(long long m) { return fast_pow(m, e, n); }
    long long decrypt(long long c) { return fast_pow(c, d, n); }
};
int main()
{
    cout<<"English or Chinese?\n";
    string temp;
    getline(cin,temp);
    if(temp=="E"||temp=="English"||temp=="En"||temp=="Eng"||temp=="England") lag=1;
    else if(temp=="C"||temp=="Ch"||temp=="Chi"||temp=="Chinese") lag=2;
    else
	{
        cout<<"I HATE YOU!";
        return 0;
    }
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
    int T;
    cin>>T;
    cin.ignore();
    RSA rsa;
    if(T==1)
	{
        if(lag==2)
		{
            cout<<"请输入两个不同的质数p和q（建议选择50-200之间的质数）:"<<endl;
            cout<<"p:";
        }
		else
		{
            cout<<"Enter two distinct primes p and q (recommend between 50-200):"<<endl;
            cout<<"p:";
        }
        cin>>rsa.p;
        if(lag==2) cout<<"q:";
        else cout<<"q:";
        cin>>rsa.q;
        rsa.init();
        ofstream outFile("D:\\secret\\rsa_keys.txt");
        outFile<<"公钥(e,n):("<<rsa.e<<","<<rsa.n<<")"<<endl;
        outFile<<"私钥(d,n):("<<rsa.d<<","<<rsa.n<<")"<<endl;
        outFile.close();
        if(lag==2) cout<<"密钥对已保存到rsa_keys.txt文件"<<endl;
        else cout<<"Key pair saved to rsa_keys.txt"<<endl;
    }
    else if(T==2||T==3)
	{
        long long key,n;
        if(lag==2) cout<<"请输入密钥（加密用公钥e，解密用私钥d）:";
        else cout<<"Enter key (use public key e for encryption,private key d for decryption):";
        cin>>key;
        if(lag==2) cout<<"请输入n:";
        else cout<<"Enter n:";
        cin>>n;
        ifstream inFile("D:\\secret\\in.txt");
        ofstream outFile("D:\\secret\\out.txt");
        char ch;
        if(T == 2)
		{
            while(inFile.get(ch))
			{
                long long m=static_cast<long long>(ch);
                if(m>=n)
				{
                    cerr<<"错误：字符值太大，请增大n"<<endl;
                    return 1;
                }
                long long c=fast_pow(m,key,n);
                outFile<<c<<" ";
            }
        }
        else
		{
            long long c;
            while(inFile >> c)
			{
                long long m=fast_pow(c,key,n);
                outFile<<static_cast<char>(m);
            }
        }
        inFile.close();
        outFile.close();
        if(lag==2)
		{
            if(T==2) cout<<"加密完成！结果已保存到out.txt"<<endl;
            else cout<<"解密完成！结果已保存到out.txt"<<endl;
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
    return 0;
}
