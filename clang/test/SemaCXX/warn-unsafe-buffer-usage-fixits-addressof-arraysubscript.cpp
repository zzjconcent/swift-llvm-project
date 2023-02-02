// RUN: %clang_cc1 -std=c++20 -Wunsafe-buffer-usage -fdiagnostics-parseable-fixits %s 2>&1 | FileCheck %s

int f(unsigned long, void *);

[[clang::unsafe_buffer_usage]]
int unsafe_f(unsigned long, void *);

void address_to_integer(int x) {
  int * p = new int[10];  
  unsigned long n = (unsigned long) &p[5];
  // CHECK-DAG: fix-it:"{{.*}}":{[[@LINE-1]]:37-[[@LINE-1]]:42}:"p.data() + 5"
  unsigned long m = (unsigned long) &p[x];
  // CHECK-DAG: fix-it:"{{.*}}":{[[@LINE-1]]:37-[[@LINE-1]]:42}:"p.data() + x"  
}

void call_argument(int x) {
  int * p = new int[10];

  f((unsigned long) &p[5], &p[x]);
  // CHECK-DAG: fix-it:"{{.*}}":{[[@LINE-1]]:21-[[@LINE-1]]:26}:"p.data() + 5"
  // CHECK-DAG: fix-it:"{{.*}}":{[[@LINE-2]]:28-[[@LINE-2]]:33}:"p.data() + x"
}

void ignore_unsafe_calls(int x) {
  int * p = new int[10];

  unsafe_f((unsigned long) &p[5],
	   &p[x]);
}


