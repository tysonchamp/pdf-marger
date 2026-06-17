#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFWriter.hh>
#include <iostream>
#include <vector>
#include <string>

void merge_pdfs(const std::string& output_file, const std::vector<std::string>& input_files) {
    try {
        QPDF out_pdf;
        out_pdf.emptyPDF();

        for (const auto& input_file : input_files) {
            QPDF in_pdf;
            in_pdf.processFile(input_file.c_str());
            QPDFPageDocumentHelper out_page_helper(out_pdf);
            QPDFPageDocumentHelper in_page_helper(in_pdf);

            std::vector<QPDFPageObjectHelper> pages = in_page_helper.getAllPages();
            for (auto& page : pages) {
                out_page_helper.addPage(page, false);
            }
        }

        QPDFWriter writer(out_pdf, output_file.c_str());
        writer.write();
        std::cout << "Successfully merged PDFs into " << output_file << std::endl;
    } catch (std::exception& e) {
        std::cerr << "Error merging PDFs: " << e.what() << std::endl;
        exit(2);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <output.pdf> <input1.pdf> <input2.pdf> [input3.pdf ...]\n";
        return 1;
    }

    std::string output_file = argv[1];
    std::vector<std::string> input_files;
    for (int i = 2; i < argc; ++i) {
        input_files.push_back(argv[i]);
    }

    merge_pdfs(output_file, input_files);

    return 0;
}
