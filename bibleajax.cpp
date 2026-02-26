/* Demo server program for Bible lookup using AJAX/CGI interface
 * By James Skon, Febrary 10, 2011
 * updated by Bob Kasper, January 2020
 * updated by Deborah Wilson, February 2026
 * Mount Vernon Nazarene University
 *
 * This sample program works using the cgicc AJAX library to
 * allow live communication between a web page and a program running on the
 * same server that hosts the web server.
 *
 * This program is run by a request from the associated html web document.
 * A Javascript client function invokes an AJAX request,
 * passing the input form data as the standard input string.
 *
 * The cgi.getElement function parses the input string, searching for the matching
 * field name, and returing a "form_iterator" oject, which contains the actual
 * string the user entered into the corresponding field. The actual values can be
 * accessed by dereferencing the form iterator twice, e.g. **verse
 * refers to the actual string entered in the form's "verse" field.
 *
 * STUDENT NAME: Nicholas Betounes
 */

#include <iostream>
#include <stdio.h>
#include <string.h>
// Included references to previous pages in with the other included programs to keep things organized
#include "Bible.h"
#include "Ref.h"
#include "Verse.h"

/* Required libraries for AJAX to function */
#include "/home/class/csc3004/cgicc/Cgicc.h"
#include "/home/class/csc3004/cgicc/HTTPHTMLHeader.h"
#include "/home/class/csc3004/cgicc/HTMLClasses.h"

using namespace std;
using namespace cgicc;

int main()
{
   /* A CGI program must send a response header with content type
    * back to the web client before any other output.
    * For an AJAX request, our response is not a complete HTML document,
    * so the response type is just plain text to insert into the web page.
    */
   cout << "Content-Type: text/plain\n\n";

   Cgicc cgi;  // create object used to access CGI request data

   // GET THE INPUT DATA
   // browser sends us a string of field name/value pairs from HTML form
   // retrieve the value for each appropriate field name
   form_iterator st = cgi.getElement("search_type");
   form_iterator book = cgi.getElement("book");
   form_iterator chapter = cgi.getElement("chapter");
   form_iterator verse = cgi.getElement("verse");
   form_iterator nv = cgi.getElement("num_verse");
   int maxChapters[67] = {
 0, // index 0 unused
 50, 40, 27, 36, 34, 24, 21, 4, 31, 24,
 22, 25, 29, 36, 10, 13, 10, 42, 150, 31,
 12, 8, 66, 52, 5, 48, 12, 14, 3, 9,
 1, 4, 7, 3, 3, 3, 2, 14, 4, 28,
 16, 24, 21, 28, 16, 16, 13, 6, 6, 4,
 4, 5, 3, 6, 4, 3, 1, 13, 5, 5,
 3, 5, 1, 1, 1, 22
   };
   int bookNum = 0;
   int chapterNum = 0;
   int verseNum = 0;
   int howMany = 1; // default for verses
   if (book != cgi.getElements().end() && **book != "")
       bookNum = book->getIntegerValue();

   if (chapter != cgi.getElements().end() && **chapter != "")
       chapterNum = chapter->getIntegerValue();

   if (verse != cgi.getElements().end() && **verse != "")
       verseNum = verse->getIntegerValue();

   if (nv != cgi.getElements().end() && **nv != "")
       howMany = nv->getIntegerValue();

   // Convert and check input data
   bool validInput = false;
   if (chapter != cgi.getElements().end())
   {
      chapterNum = chapter->getIntegerValue();
      if (chapterNum > maxChapters[bookNum])
      {
         cout << "<p>The chapter number (" << chapterNum << ") is too high.</p>" << endl;
      }
      else if (chapterNum <= 0)
      {
         cout << "<p>The chapter must be a positive number.</p>" << endl;
      }
      else
      {
         validInput = true;
      }
   }

   // TODO: OTHER INPUT VALUE CHECKS ARE NEEDED ... but that's up to you!

   bool bookOk = false;
   bool verseOk = false;
   bool nvOk = false;

   /* BOOK CHECK */
   if (book != cgi.getElements().end())
   {
       int bookNum = book->getIntegerValue();
       if (bookNum >= 1 && bookNum <= 66)
           bookOk = true;
       else
           cout << "<p>The book number must be between 1 and 66.</p>" << endl;
   }
   else
   {
       cout << "<p>Missing book.</p>" << endl;
   }

   /* VERSE CHECK */
   if (verse != cgi.getElements().end())
   {
       int verseNum = verse->getIntegerValue();
       if (verseNum > 0)
           verseOk = true;
       else
           cout << "<p>The verse must be a positive number.</p>" << endl;
   }
   else
   {
       cout << "<p>Missing verse.</p>" << endl;
   }

   /* NUM VERSE CHECK */
   if (nv != cgi.getElements().end())
   {
       int nvNum = nv->getIntegerValue();
       if (nvNum > 0)
           nvOk = true;
       else
           cout << "<p>The number of verses must be positive.</p>" << endl;
   }
   else
   {
       cout << "<p>Missing number of verses.</p>" << endl;
   }

   /* TODO: PUT CODE HERE TO CALL YOUR BIBLE CLASS FUNCTIONS
    *        TO LOOK UP THE REQUESTED VERSES
    */
   // Get's bible object from server
   Bible webBible("/home/class/csc3004/Bibles/web-complete");

   Ref ref(bookNum, chapterNum, verseNum);
   LookupResult result;
   Verse v = webBible.lookup(ref, result);


   if (result == SUCCESS)
   {
       // Track current position
       int currentBook = bookNum;
       int currentChapter = chapterNum;
       int currentVerse = verseNum;

       // Display first verse
       cout << "<p>";
       v.display();
       cout << "</p>";

       // Loop for additional verses
       for (int i = 1; i < howMany; i++)
       {
           // Move to next verse
           currentVerse++;

           // Try next verse in current chapter
           Ref refCheck(currentBook, currentChapter, currentVerse);
           LookupResult nextResult;
           v = webBible.lookup(refCheck, nextResult);

           // If verse doesn't exist, move to next chapter
           if (nextResult != SUCCESS)
           {
               currentChapter++;
               currentVerse = 1; // start at first verse of next chapter

               // If chapter exceeds maxChapters, stop
               if (currentChapter > maxChapters[currentBook])
               {
                   cout << "<p><em>No more verses available.</em></p>";
                   break;
               }

               // Try first verse of next chapter
               Ref refNext(currentBook, currentChapter, currentVerse);
               v = webBible.lookup(refNext, nextResult);

               if (nextResult != SUCCESS)
               {
                   cout << "<p><em>No more verses available.</em></p>";
                   break;
               }
           }

           // Display the verse
           cout << "<p>";
           v.display();
           cout << "</p>";
       }
   }
   else
   {
       cout << "<p>Verse not found.</p>";
   }

   /* SEND BACK THE RESULTS
    * Finally we send the result back to the client on the standard output stream
    * in HTML text format.
    * This string will be inserted as is inside a container on the web page,
    * so we must include HTML formatting commands to make things look presentable!
    */
   if (validInput)
   {
      cout << "Search Type: <b>" << **st << "</b>" << endl;
      cout << "<p>Your result: "
           << **book << " " << **chapter << ":" << **verse
           << "<em> The " << **nv
           << " actual verse(s) retreived from the server should go here!</em></p>" << endl;
   }
   else
   {
      cout << "<p>Invalid Input: <em>report the more specific problem.</em></p>" << endl;
   }

   return 0;
}
