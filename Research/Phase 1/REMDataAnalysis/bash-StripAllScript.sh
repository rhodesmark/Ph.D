#!/bin/bash
awk -F',' 'NR==1 || /United Kingdom/' year_1986.csv > year_1986_uk.csv