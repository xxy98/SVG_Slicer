#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;

int FileByteSize(string Path, string Content){
    int ByteSize;
    string NameBuffFile = "tmp.tmp";
    string PathBuffFile = Path + "\\" + NameBuffFile;
    FILE *BuffFileW = fopen(PathBuffFile.c_str(),"w");
    fputs(Content.c_str(),BuffFileW);
    fclose(BuffFileW);
    FILE *BuffFileR = fopen(PathBuffFile.c_str(),"r");
    fseek(BuffFileR, 0, SEEK_END);
    ByteSize = ftell(BuffFileR);
    fclose(BuffFileR);
    remove(PathBuffFile.c_str());
    return ByteSize;
}

int main() {
//    system("CHCP 65001>nul");

    locale loc = locale::global(locale(""));
    string te = "测试";
    cout<<te<<endl;
    cout<<"SVG切片脚本，适用于Gran Turismo系列游戏的SVG文件上传系统。XuX撰写。\n";
    string Path, NameOriFile, PathOriFile;
//    cout << "Path: ";
    cout << "路径:\n";
    getline(cin,Path);
//    cout << "Name of SVG file to slice: ";
    cout << "需要切片的SVG文件名称:\n";
    getline(cin,NameOriFile);
    PathOriFile = Path + "\\" + NameOriFile;

    FILE *OriFile = fopen(PathOriFile.c_str(),"r");
    if (OriFile == NULL){
        cout<<"无此文件.\n按任意键以退出.\n";
        getchar();
        return -1;
    }

    fseek(OriFile,0,SEEK_END);
    const int OriSize = ftell(OriFile);
    int NumOfSlice = OriSize / 15500 + 1;
//    cout << "The size of Original SVG file is " << OriSize << " bytes. Estimated slice number is " << NumOfSlice << ".\n";
    cout << "原始SVG文件大小为 " << OriSize << " 字节.预计切片为 " << NumOfSlice << " 个文件.\n";

    int CountOfSlice = 0;
    int HeadSize, CurrPathSize, CurrFileSize;
    string Head;
    char buff[512];
    string CurrLine, CurrPath, BuffPath;
    FILE *CurrFile;
    string NameCurrFile, PathCurrFile;
    bool flag = true;
    HeadSize = 0;
    fseek(OriFile,0,SEEK_SET);
    while (flag){
        fgets(buff, 500, OriFile);
        CurrLine = string(buff);
        for (int i=0; i<=CurrLine.size()-5; i++) {
            if (CurrLine.substr(i,5)=="<path") flag = false;
        }

        if (flag)
        {
//            HeadSize += CurrLine.size();
            Head += CurrLine;
            flag = true;
        }
        else{
            flag = false;
        }
    }
    HeadSize = FileByteSize(Path, Head);

    fseek(OriFile,-1*CurrLine.size()-1,SEEK_CUR);
    flag = true;
    BuffPath = "";
    bool FileFull, EOFile;
    CurrPathSize = 0;
    int EOPath;
    int EOFilePos;
    EOFile = false;
    while (flag && !EOFile){
        CountOfSlice++;
        NameCurrFile = to_string(CountOfSlice) + ".svg";
        PathCurrFile = Path + "\\" + NameCurrFile;
        CurrFile = fopen(PathCurrFile.c_str(),"w+");
        fputs(Head.c_str(),CurrFile);
        fputs(BuffPath.c_str(), CurrFile);
        CurrFileSize = HeadSize + FileByteSize(Path, BuffPath);
        FileFull = false;
        while (CurrFileSize < 15000 && !FileFull && !EOFile){
            fgets(buff, 500, OriFile);
            CurrLine = string(buff);
            EOPath = CurrLine.find("/>");
            EOFilePos = CurrLine.find("</svg>");
            if (EOFilePos != CurrLine.npos) EOFile = true;
            if (EOPath != CurrLine.npos) {//一个Path结束
                CurrPath += CurrLine;
                CurrPathSize = FileByteSize(Path, CurrPath);
                if (CurrPathSize > 15000) {
//                    cout << "=========== STOPPED ===========\n" << "==== Single path too large ====\n";
                    cout << "中止!单个路径过大,请简化路径.\n按任意键以退出.\n";
                    getchar();
                    return -2;
                } else {
                    if (CurrFileSize + CurrPathSize + 6 < 15000) {
                        fputs(CurrPath.c_str(), CurrFile);
                        CurrFileSize += CurrPathSize;
                    } else {
                        BuffPath = CurrPath;
                        FileFull = true;
                    }
                    CurrPath = "";
                    CurrPathSize = 0;
                }
            } else {
                CurrPath += CurrLine;
                CurrPathSize = FileByteSize(Path, CurrPath);
            }
            flag = !feof(OriFile);
        }

        fputs("</svg>",CurrFile);
        CurrFileSize += 6;
//        cout << "Slice saved to " << PathCurrFile << " as a " << CurrFileSize << " byte file.\n";
        cout << "切片被保存至 " << PathCurrFile << " ,大小为 " << CurrFileSize << " 字节.\n";
        fclose(CurrFile);
    }

//    cout << "Slice successes with " << CountOfSlice << " SVG files.\n";
    cout << "切片成功,共 " << CountOfSlice << " 个SVG文件.\n按任意键以退出.\n";
    fclose(OriFile);
    getchar();
    return 0;
}
