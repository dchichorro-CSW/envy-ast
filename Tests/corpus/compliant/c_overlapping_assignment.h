/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_overlapping_assignment.h
* Description: Companion header of c_overlapping_assignment.c.
********************************************************************************
*/

/* Companion header for c_overlapping_assignment.c: the union lives here so that
   Rule 19.2's finding, which belongs to the definition, stays out of the file under
   test. */
#ifndef C_OVERLAPPING_ASSIGNMENT_H
#define C_OVERLAPPING_ASSIGNMENT_H

union Word   //@ R133
{
    short half;   //@ R207
    int   whole;   //@ R207
    char  bytes[4];
};

#endif /* C_OVERLAPPING_ASSIGNMENT_H */
