/* This file is part of GDB, the GNU debugger.

   Copyright 2026 Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

__attribute__ ((noinline))
int
add6 (int a, int b, int c, int d, int e, int f)
{
  return a + b + c + d + e + f;
}

__attribute__ ((noinline))
int
add2 (int a, int b)
{
  return a + b;
}

extern int do_call4 (void);
extern int do_call8 (void);
extern int do_call12 (void);

/* Explicit call4, call8, and call12 wrappers so all three windowed
   CALLINC values are exercised.  Each wrapper fills a2..a7 (or a2..a5
   for call4, where a6..a11 are outgoing) with sentinel values so a
   stale read of the unrotated window cannot match the real arguments.  */

asm (".text\n\t"
     ".align 4\n\t"
     ".globl do_call4\n\t"
     ".type do_call4, @function\n"
     "do_call4:\n\t"
     "entry a1, 32\n\t"
     "movi a2, 0x111\n\t"
     "movi a3, 0x222\n\t"
     "movi a4, 0x333\n\t"
     "movi a5, 0x444\n\t"
     "movi a6, 11\n\t"
     "movi a7, 12\n\t"
     "movi a8, 13\n\t"
     "movi a9, 14\n\t"
     "movi a10, 15\n\t"
     "movi a11, 16\n\t"
     "call4 add6\n\t"
     "mov.n a2, a6\n\t"
     "retw.n\n\t"

     ".align 4\n\t"
     ".globl do_call8\n\t"
     ".type do_call8, @function\n"
     "do_call8:\n\t"
     "entry a1, 32\n\t"
     "movi a2, 0x111\n\t"
     "movi a3, 0x222\n\t"
     "movi a4, 0x333\n\t"
     "movi a5, 0x444\n\t"
     "movi a6, 0x555\n\t"
     "movi a7, 0x666\n\t"
     "movi a10, 21\n\t"
     "movi a11, 22\n\t"
     "movi a12, 23\n\t"
     "movi a13, 24\n\t"
     "movi a14, 25\n\t"
     "movi a15, 26\n\t"
     "call8 add6\n\t"
     "mov.n a2, a10\n\t"
     "retw.n\n\t"

     ".align 4\n\t"
     ".globl do_call12\n\t"
     ".type do_call12, @function\n"
     "do_call12:\n\t"
     "entry a1, 32\n\t"
     "movi a2, 0x111\n\t"
     "movi a3, 0x222\n\t"
     "movi a4, 0x333\n\t"
     "movi a5, 0x444\n\t"
     "movi a6, 0x555\n\t"
     "movi a7, 0x666\n\t"
     "movi a14, 31\n\t"
     "movi a15, 32\n\t"
     "call12 add2\n\t"
     "mov.n a2, a14\n\t"
     "retw.n\n\t");

int
main (void)
{
  return do_call4 () + do_call8 () + do_call12 ();
}
