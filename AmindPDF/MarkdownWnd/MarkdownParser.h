



#pragma once

#include <afx.h>
#include <vector>

namespace MarkdownWnd {

enum class InlineKind {
    Text,
    Bold,
    Italic,
    BoldItalic,
    Code,
    Link,
    Image,
    LineBreak,
};

struct Inline {
    InlineKind kind;
    CString    text; 
    CString    url;  
};

enum class BlockKind {
    Heading,
    Paragraph,
    CodeBlock,
    Quote,
    ListItem,
    HorizontalRule,
};

struct Block {
    BlockKind           kind = BlockKind::Paragraph;
    int                 level = 0;       
    bool                ordered = false; 
    int                 listIndex = 0;   
    CString             codeText;        
    CString             codeLang;        
    std::vector<Inline> inlines;         
};

class CMarkdownParser
{
public:
    
    static std::vector<Block> Parse(const CString& md);

    
    static void ParseInlines(const CString& line, std::vector<Inline>& out);
};

} 
