#include <stdio.h>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream>
#include <cstring>
#include <string>

static int fileWriter_id = 0;

//ThIO Threaded I/O
class Workload {
   public:
      struct sharedResource{
         unsigned int dataPattern;
         unsigned int numLines;
         int fd;
         std::string fileToWrite;
         pthread_mutex_t mutex;
      };

      void setDataPattern(unsigned int dataPattern)
      { shareRes.dataPattern = dataPattern; }

      void setNumLines(unsigned int numLines)
      { shareRes.numLines = numLines; }

      void setFile(std::string filename)
      { shareRes.fileToWrite = filename; }

      std::string getFile() { return shareRes.fileToWrite; }
      unsigned int getNumLines() { return shareRes.numLines; }
      unsigned int getDataPattern() { return shareRes.dataPattern; }

      bool startAndWait()
      {
         if (shareRes.fileToWrite.empty())
         { std::cout << "There is no file to write to" << std::endl; return false; }

         if (shareRes.numLines == 0)
         { std::cout << "The num lines to write to is 0" << std::endl; return false; }

         int fileDes  = open(shareRes.fileToWrite.c_str(), O_TRUNC | O_WRONLY | O_CREAT | O_APPEND, 0644);
         shareRes.fd  = fileDes;

         pthread_mutex_init(&shareRes.mutex, nullptr);

         if (fileDes < 0)
         { std::cout << "FAILED TO OPEN FILE" << std::endl; return false; }

         pthread_create(&fileWriter, nullptr, startFileWriter, (void*)&shareRes);

         pthread_join(fileWriter, nullptr);

         pthread_mutex_destroy(&shareRes.mutex);

         close(fileDes);

         return true;
      }

   private:
      sharedResource shareRes;
      pthread_t fileWriter;
      static void *startFileWriter(void* data){
         const int id = fileWriter_id++;
         int randSleep = (rand() % 5) + 1;

         sharedResource *sharedInfo = (sharedResource *)data;
         std::string currThreadFile = sharedInfo->fileToWrite + std::to_string(id);

         std::string dataPatternStr = std::to_string(sharedInfo->dataPattern);
         dataPatternStr += " - " + std::to_string(id) + "\n";
         pthread_mutex_lock(&sharedInfo->mutex);

         printf("fileWriter_%u, my dataPattern is 0x%X, I will write to file %s, "
                "and will sleep for %u secs\n", id, sharedInfo->dataPattern, currThreadFile.c_str(), randSleep);

         for (unsigned int line = 0; line < sharedInfo->numLines; line++)
         {
            write(sharedInfo->fd, dataPatternStr.c_str(), dataPatternStr.size());
         }

         pthread_mutex_unlock(&sharedInfo->mutex);

         sleep(randSleep);

         printf("ending fileWriter_%u\n", id);

         return nullptr;
      }
};

int main (){
   srand(static_cast<unsigned int>(time(0)));
   Workload wl;
   wl.setDataPattern(0xBEFF);
   wl.setNumLines(12);
   wl.setFile("testing_file.txt");

   wl.startAndWait();

   return 0;
}
