//#include <iostream>
//#include <string>
//#include <map>
//#include <vector>
//#include <cmath>
//#include <cctype>
//#include <algorithm>
//#include <numeric>
//#include <fstream>
//#include <sstream>
#include<bits/stdc++.h> 
using namespace std;
// ==================== 语言模型配置 ====================
struct LanguageModel {
    map<char, double> letter_freq;//单字母频率  
    map<string, double> bigram_freq;//双字母组合频率
    map<string, double> common_words;//常见单词    
    double avg_word_length;//平均单词长度
};
// ==================== 英文语言模型数据 ====================
const LanguageModel ENGLISH_MODEL = {
    // 单字母频率（百分比）
    {{'E', 12.70}, {'T', 9.10}, {'A', 8.20}, {'O', 7.50}, {'I', 6.97},
     {'N', 6.75}, {'S', 6.33}, {'H', 6.09}, {'R', 5.99}, {'D', 4.25},
     {'L', 4.03}, {'C', 2.78}, {'U', 2.76}, {'M', 2.41}, {'W', 2.36},
     {'F', 2.23}, {'G', 2.02}, {'Y', 1.97}, {'P', 1.93}, {'B', 1.49},
     {'V', 0.98}, {'K', 0.77}, {'J', 0.15}, {'X', 0.15}, {'Q', 0.10},
     {'Z', 0.07}},
    
    // 常见双字母组合（相对频率）
    {{"TH", 1.52}, {"HE", 1.28}, {"IN", 0.94}, {"ER", 0.94}, {"AN", 0.82},
     {"RE", 0.68}, {"ND", 0.63}, {"AT", 0.59}, {"ON", 0.57}, {"NT", 0.56}},
    
    // 常见单词（每百万词中出现次数）
    {{"THE", 80000}, {"AND", 40000}, {"ING", 30000}, {"HER", 12000}, 
     {"HAT", 9000}, {"HIS", 9000}, {"THAT", 8000}},
    
    // 平均单词长度
    4.7
};
// ==================== 文本分析工具 ====================
struct TextAnalysis {
    map<char, int> letter_counts;
    map<string, int> bigram_counts;
    vector<string> words;
    int total_letters=0;
    int total_words=0;
};
TextAnalysis analyzeText(const string& text)
{
    TextAnalysis result;
    string current_word;
    // 一 统计字母、单词
    for(size_t i=0;i<text.size();i++)
	{
        char c=toupper(text[i]);
        if(isalpha(c))
		{
            result.letter_counts[c]++;
            result.total_letters++;
            current_word+=c;
            if(i>0&&isalpha(text[i-1]))
			{
                string bigram=string(1,toupper(text[i-1]))+c;
                result.bigram_counts[bigram]++;
            }
        }
		else if(!current_word.empty())
		{
            result.words.push_back(current_word);
            current_word.clear();
        }
    }
    // add last单词
    if(!current_word.empty()) result.words.push_back(current_word);
    result.total_words=result.words.size();
    return result;
}
// ==================== 统计检验 ====================
double calculateChiSquared(const TextAnalysis& analysis,const LanguageModel& model)
{
    double chi_squared=0.0;
    // 单字母卡方检验
    for(char c='A';c<='Z';c++)
	{
        double observed=0.0;
        try {
            observed=analysis.letter_counts.at(c);
        }
		catch (const std::out_of_range&) {
            observed=0.0;
        }
        //debug，防止猝死 
        double expected=model.letter_freq.at(c)*analysis.total_letters/100.0;
        if(expected>0) chi_squared+=pow(observed-expected,2)/expected;
    }
    return chi_squared;
}
double calculateBigramScore(const TextAnalysis& analysis,const LanguageModel& model)
{
    double score=0.0;
    int matched_bigrams=0;
    for(const auto& bigram : model.bigram_freq)
	{
        if(analysis.bigram_counts.count(bigram.first))
		{
            score+=bigram.second*analysis.bigram_counts.at(bigram.first);
            matched_bigrams++;
        }
    }
    // 归一！nnd 调了半天 
    if(matched_bigrams>0) score/=matched_bigrams;
    return score;
}
double calculateWordScore(const TextAnalysis& analysis,const LanguageModel& model)
{
    double score=0.0;
    int matched_words=0;
    for(const string& word : analysis.words)
	{
        if(model.common_words.count(word))
		{
            score+=model.common_words.at(word);
            matched_words++;
        }
    }
    // 归一！同上 
    if(matched_words>0) score/=matched_words;
    return score;
}
// ==================== 动态阈值计算 ====================
struct DetectionThresholds {
    double chi_squared;
    double bigram;
    double word;
};
DetectionThresholds calculateDynamicThresholds(const TextAnalysis& analysis)
{
    DetectionThresholds thresholds;
    // 动态调整
    double length_factor=min(1.0,max(0.0,(analysis.total_letters-20.0)/100.0));
    // 卡方阈值 小严
    thresholds.chi_squared=150.0-100.0*length_factor;
    // 双字母分数阈值 大好
    thresholds.bigram=0.3+0.5*length_factor;
    // 单词分数阈值 大好
    thresholds.word=5000.0+5000.0*length_factor;
    return thresholds;
}
// ==================== 主检测函数 ====================
bool isEnglishText(const string& text,bool debug=false)
{
    // 文本分析
    TextAnalysis analysis=analyzeText(text);
    // 指标
    double chi_squared=calculateChiSquared(analysis,ENGLISH_MODEL);
    double bigram_score=calculateBigramScore(analysis,ENGLISH_MODEL);
    double word_score=calculateWordScore(analysis,ENGLISH_MODEL); 
    // 阈值
    DetectionThresholds thresholds = calculateDynamicThresholds(analysis);
    //调试输出
    if(debug)
	{
        cout<<"=== 文本分析结果 ==="<<endl;
        cout<<"字母总数: "<<analysis.total_letters<<endl;
        cout<<"单词总数: "<<analysis.total_words<<endl;
        cout<<"卡方值: "<<chi_squared << " (阈值: "<<thresholds.chi_squared<<")"<<endl;
        cout<<"双字母分数: "<<bigram_score<<" (阈值: "<<thresholds.bigram<<")"<<endl;
        cout<<"单词分数: "<<word_score<<" (阈值: "<<thresholds.word<<")"<<endl;
    }
    // mix 
    bool chi_test=chi_squared<thresholds.chi_squared;
    bool bigram_test=bigram_score>thresholds.bigram;
    bool word_test=word_score>thresholds.word;
    // 最终 2+
    int passed_tests=chi_test+bigram_test+word_test;
    return passed_tests>=2;
}
// ==================== 测试案例 ====================
//void runTestCases()
//{
//    vector<pair<string, string>> test_cases = {
//        {"Perfect English", "The quick brown fox jumps over the lazy dog."},
//        {"Short English", "Hello world"},
//        {"Gibberish", "Xqtw zyx abc def ghi jkl"},
//        {"Punctuation", "This, that, and the other!"},
//        {"Numbers", "There are 123 numbers here"},
//        {"Mixed Case", "ThIs TeXt HaS MiXeD CaSeS"},
//        {"Edge Case", "A"},
//        {"Empty String", ""},
//        {"Long Text", "This is a longer passage of English text designed to test the system's ability to handle more substantial inputs. It contains multiple sentences and a variety of vocabulary to properly evaluate the detection algorithms."}
//    };
//    
//    cout << "===== 英文检测系统测试 =====" << endl;
//    for (const auto& test_case : test_cases) {
//        cout << "\n测试案例: " << test_case.first << endl;
//        cout << "文本: " << test_case.second << endl;
//        bool result = isEnglishText(test_case.second, true);
//        cout << "判定结果: " << (result ? "英文" : "非英文") << endl;
//    }
//}

// ==================== 主函数 ====================
int main()
{
//    runTestCases();
    // 交互式测试
    while (true) {
        cout << "\n输入要检测的文本（或输入'quit'退出）: ";
        string input;
        getline(cin, input);
        
        if (input == "quit") break;
        
        bool result = isEnglishText(input,true);
        cout << "判定结果: " << (result ? "英文" : "非英文") << endl;
    }
    return 0;
}
