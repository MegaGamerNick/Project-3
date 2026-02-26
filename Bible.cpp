/* Bible class function definitions
 * Computer Science, MVNU
 * CSC-3004 Introduction to Software Development
 *
 * NOTE: You may add code to this file, but do not
 * delete any code or delete any comments.
 *
 * STUDENT NAME: Nicholas Betounes
 */

#include "Ref.h"
#include "Verse.h"
#include "Bible.h" 
#include <iostream>
#include <fstream>
#include <string>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

// Default constructor
Bible::Bible()
{ 
   infile = "/home/class/csc3004/Bibles/web-complete";
}

// Constructor – pass bible filename
Bible::Bible(const string s) { infile = s; }

// REQUIRED: lookup finds a given verse in this Bible
Verse Bible::lookup(Ref ref, LookupResult& status)
{ 
   // TODO: scan the file to retrieve the line that holds ref ...
	ifstream bibleFile(infile.c_str());
	string line;

	while (getline(bibleFile, line)) {
		Verse temp(line);              // build Verse from line
		if (temp.getRef() == ref)      // compare Refs
		{
			status = SUCCESS;
			return temp;
		}
	}
	
   // update the status variable
   status = OTHER; // placeholder until retrieval is attempted
	
   // create and return the verse object
   Verse aVerse;   // default verse, to be replaced by a Verse object
	                // that is constructed from a line in the file.
   return(aVerse);
}

// REQUIRED: Return the next verse from the Bible file stream if the file is open.
// If the file is not open, open the file and return the first verse.
Verse Bible::nextVerse(LookupResult& status)
{
    if (!isOpen)
    {
        instream.open(infile);
        if (!instream)
        {
            status = OTHER;
            return Verse();
        }
        isOpen = true;
    }

    string line;
    if (getline(instream, line))
    {
        status = SUCCESS;
        return Verse(line);
    }
    else
    {
        status = OTHER;
        return Verse();
    }
}
// REQUIRED: Return an error message string to describe status
string Bible::error(LookupResult status)
{
   return "Invalid Entry Please try again";
}

void Bible::display()
{
   cout << "Bible file: " << infile << endl;
}
	
// OPTIONAL access functions
// OPTIONAL: Return the reference after the given ref
Ref Bible::next(const Ref ref, LookupResult& status)
{
   return ref;
}

// OPTIONAL: Return the reference before the given ref
Ref Bible::prev(const Ref ref, LookupResult& status)
{
   return ref;
}
