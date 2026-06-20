#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include <string>
using namespace std;

class ReportGenerator {
public:
    // We make this a 'static' method. This means we don't need to create a 
    // ReportGenerator object (like 'ReportGenerator rg;') to use it. 
    // We can just call ReportGenerator::exportUserReport() directly!
    static void exportUserReport(int userId, const string& outCsvFile);
};

#endif