#include <iostream>
#include <string>
using namespace std;

// ---------- Product ----------
class Page {
public:
    virtual ~Page() {}
    virtual string GetName() const = 0;
};

// ---------- Concrete Products ----------
class SkillsPage : public Page {
public:
    string GetName() const override { return "SkillsPage"; }
};

class EducationPage : public Page {
public:
    string GetName() const override { return "EducationPage"; }
};

class ExperiencePage : public Page {
public:
    string GetName() const override { return "ExperiencePage"; }
};

class IntroductionPage : public Page {
public:
    string GetName() const override { return "IntroductionPage"; }
};

class ResultsPage : public Page {
public:
    string GetName() const override { return "ResultsPage"; }
};

class ConclusionPage : public Page {
public:
    string GetName() const override { return "ConclusionPage"; }
};

class SummaryPage : public Page {
public:
    string GetName() const override { return "SummaryPage"; }
};

class BibliographyPage : public Page {
public:
    string GetName() const override { return "BibliographyPage"; }
};

// ---------- Abstract Product (Document) ----------
class Document {
protected:
    Page* pages[10];   // Fixed array instead of vector
    int pageCount;
public:
    Document() : pageCount(0) {}

    virtual ~Document() {
        for (int i = 0; i < pageCount; i++) {
            delete pages[i];
        }
    }

    void AddPage(Page* page) {
        if (pageCount < 10) {
            pages[pageCount++] = page;
        }
    }

    int GetPageCount() const { return pageCount; }

    Page* GetPage(int index) const {
        return (index >= 0 && index < pageCount) ? pages[index] : nullptr;
    }
};

// ---------- Concrete Products (Documents) ----------
class Resume : public Document {};
class Report : public Document {};

// ---------- Creator ----------
class DocumentCreator {
protected:
    Document* doc;
public:
    virtual ~DocumentCreator() { delete doc; }
    Document* GetDocument() const { return doc; }

    virtual void CreateDocument() = 0;
};

// ---------- Concrete Creators ----------
class ResumeCreator : public DocumentCreator {
public:
    ResumeCreator() {
        doc = new Resume();
        CreateDocument();
    }
    void CreateDocument() override {
        doc->AddPage(new SkillsPage());
        doc->AddPage(new EducationPage());
        doc->AddPage(new ExperiencePage());
    }
};

class ReportCreator : public DocumentCreator {
public:
    ReportCreator() {
        doc = new Report();
        CreateDocument();
    }
    void CreateDocument() override {
        doc->AddPage(new IntroductionPage());
        doc->AddPage(new ResultsPage());
        doc->AddPage(new ConclusionPage());
        doc->AddPage(new SummaryPage());
        doc->AddPage(new BibliographyPage());
    }
};

// ---------- Client Code ----------
int main() {
    DocumentCreator* creators[2];
    creators[0] = new ResumeCreator();
    creators[1] = new ReportCreator();

    for (int i = 0; i < 2; i++) {
        cout << "\nCreator " << i + 1 << " --" << endl;
        Document* doc = creators[i]->GetDocument();
        for (int j = 0; j < doc->GetPageCount(); j++) {
            cout << " " << doc->GetPage(j)->GetName() << endl;
        }
    }

    for (int i = 0; i < 2; i++) delete creators[i];

    return 0;
}
