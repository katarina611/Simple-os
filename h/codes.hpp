//
// Created by os on 8/17/25.
//

#ifndef PROJECT_BASE_V1_1_SYSCALL_CODES_HPP
#define PROJECT_BASE_V1_1_SYSCALL_CODES_HPP

#define SYSCALL_MEM_ALLOC       		 0x01
#define SYSCALL_MEM_FREE        		 0x02
#define SYSCALL_GET_MEM_FREE_SPACE 		 0x03
#define SYSCALL_GET_LARGEST_FREE_BLOCK   0x04
#define SYSCALL_THREAD_CREATE   		 0x11
#define SYSCALL_THREAD_EXIT     		 0x12
#define SYSCALL_THREAD_DISPATCH 		 0x13
#define SYSCALL_SEM_OPEN        		 0x21
#define SYSCALL_SEM_CLOSE       		 0x22
#define SYSCALL_SEM_WAIT        		 0x23
#define SYSCALL_SEM_SIGNAL      		 0x24
#define SYSCALL_GETC            		 0x41
#define SYSCALL_PUTC            		 0x42
#define SYSCALL_SWITCH_MODE     		 0x46

#define SSTATUS_SIE  (1 << 1)
#define SSTATUS_SPIE  (1 << 5)
#define  SSTATUS_SPP  (1 << 8)

#endif //PROJECT_BASE_V1_1_SYSCALL_CODES_HPP