//
// Created by os on 8/19/25.
//

#ifndef PROJECT_BASE_V1_1_SYSCALL_CPP_HPP
#define PROJECT_BASE_V1_1_SYSCALL_CPP_HPP
#include "syscall_c.h"
#include "TCB.hpp"

class Semaphore {
public:

  Semaphore (unsigned init = 1);
  virtual ~Semaphore ();

  int wait ();
  int signal ();

private:
  sem_t myHandle;

};


class Thread {
public:
  Thread(void (*body)(void*), void* arg);
  virtual ~Thread();

  int start();

  static void dispatch();
  static int sleep(time_t);
  bool isThreadFinished() { return myHandle->isFinished();}

private:
  void (*body)(void*);
  void* arg;

protected:
  thread_t myHandle;
  Thread();
  virtual void run() {}


};



class PeriodicThread : public Thread {
public:
  void terminate ();

protected:
  PeriodicThread (time_t period);
  virtual void periodicActivation () {}

private:
  time_t period;
};


class Console {
public:
  static char getc ();
  static void putc (char);
};
#endif  //PROJECT_BASE_V1_1_SYSCALL_CPP_HPP
