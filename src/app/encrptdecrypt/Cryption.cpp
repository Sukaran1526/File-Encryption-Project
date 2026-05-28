#include"Cryption.hpp"
#include"../processes/Task.hpp"
#include "../filehandling/readenvp.hpp"
#include<ctime>
#include<iomanip>

int executeCryption(const std::string & taskdata){
    Task task=Task::fromString(taskdata);
    ReadEnv readEnv;
    std::string envKey=readEnv.getenv();
    int key=std::stoi(envKey);

    if(task.action==Action::ENCRYPT){
        char ch;
        while(task.f_stream.get(ch)){
            ch=(ch+key)%256; // Simple XOR encryption
            task.f_stream.seekp(-1,std::ios::cur);
            task.f_stream.put(ch);
        }
        task.f_stream.close();
    }
    else if(task.action==Action::DECRYPT){
        char ch;
        while(task.f_stream.get(ch)){
            ch=(ch-key+256)%256; // Simple XOR decryption
            task.f_stream.seekp(-1,std::ios::cur);
            task.f_stream.put(ch);
        }
        task.f_stream.close();
    }

    std::time_t t=std::time(nullptr);
    std::tm* now=std::localtime(&t);
    std::cout<<"Exiting the encryption/decryption process at "<<std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S")<<std::endl;
    return 0;
}
