#include <string>
#include <iostream>
#include <algorithm>

class Text 
{
public:
    virtual void render(const std::string& data) const 
    {
        std::cout << data;
    }

    virtual ~Text() = default;
};

class DecoratedText : public Text 
{
public:
    explicit DecoratedText(Text* text) : text_(text) 
    {}

    virtual ~DecoratedText() 
    {
        delete text_;
    }

protected:
    Text* text_;
};

class Paragraph : public DecoratedText 
{
public:
    explicit Paragraph(Text* text) : DecoratedText(text) 
    {}

    void render(const std::string& data) const override 
    {
        std::cout << "<p>";
        text_->render(data);
        std::cout << "</p>";
    }
};

class Reversed : public DecoratedText 
{
public:
    explicit Reversed(Text* text) : DecoratedText(text) 
    {}

    void render(const std::string& data) const override 
    {
        std::string reversed_data = data;
        std::reverse(reversed_data.begin(), reversed_data.end());
        text_->render(reversed_data);
    }
};

class Link : public DecoratedText 
{
public:
    explicit Link(Text* text) : DecoratedText(text) 
    {}

    void render(const std::string& href, const std::string& data) const 
    {
        std::cout << "<a href=" << href << ">";
        text_->render(data);
        std::cout << "</a>";
    }

    void render(const std::string& data) const override 
    {
        render("", data);
    }
};

class ItalicText : public DecoratedText 
{
public:
    explicit ItalicText(Text* text) : DecoratedText(text) 
    {}

    void render(const std::string& data) const override 
    {
        std::cout << "<i>";
        text_->render(data);
        std::cout << "</i>";
    }
};

class BoldText : public DecoratedText 
{
public:
    explicit BoldText(Text* text) : DecoratedText(text) 
    {}

    void render(const std::string& data) const override 
    {
        std::cout << "<b>";
        text_->render(data);
        std::cout << "</b>";
    }
};

int main(int argc, char** argv) 
{
    auto text_block = new ItalicText(new BoldText(new Text()));
    text_block->render("Hello world");
    std::cout << std::endl;
    delete text_block;

    auto paragraph = new Paragraph(new Text());
    paragraph->render("Hello world");
    std::cout << std::endl;
    delete paragraph;

    auto reversed = new Reversed(new Text());
    reversed->render("Hello world");
    std::cout << std::endl;
    delete reversed;

    auto link = new Link(new Text());
    link->render("netology.ru", "Hello world");
    std::cout << std::endl;
    delete link;

    auto combined = new Paragraph(new BoldText(new Reversed(new Text())));
    combined->render("Hello world");
    std::cout << std::endl;
    delete combined;

    return EXIT_SUCCESS;
}