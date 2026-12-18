
#include "pch.h"
#include "MarkdownParser.h"

namespace MarkdownWnd {

static CString TrimRight(const CString& s)
{
    CString r = s;
    while (!r.IsEmpty()) {
        TCHAR c = r[r.GetLength() - 1];
        if (c == _T(' ') || c == _T('\t') || c == _T('\r')) r.Delete(r.GetLength() - 1);
        else break;
    }
    return r;
}

static CString TrimLeft(const CString& s)
{
    int i = 0;
    while (i < s.GetLength() && (s[i] == _T(' ') || s[i] == _T('\t'))) ++i;
    return s.Mid(i);
}

static int CountLeading(const CString& s, TCHAR ch)
{
    int n = 0;
    while (n < s.GetLength() && s[n] == ch) ++n;
    return n;
}


static std::vector<CString> SplitLines(const CString& md)
{
    std::vector<CString> lines;
    int start = 0;
    for (int i = 0; i <= md.GetLength(); ++i) {
        if (i == md.GetLength() || md[i] == _T('\n')) {
            CString ln = md.Mid(start, i - start);
            if (!ln.IsEmpty() && ln[ln.GetLength() - 1] == _T('\r'))
                ln.Delete(ln.GetLength() - 1);
            lines.push_back(ln);
            start = i + 1;
        }
    }
    return lines;
}


static bool IsHRule(const CString& s)
{
    CString t = s; t.Replace(_T(" "), _T("")); t.Replace(_T("\t"), _T(""));
    if (t.GetLength() < 3) return false;
    TCHAR c = t[0];
    if (c != _T('-') && c != _T('*') && c != _T('_')) return false;
    for (int i = 1; i < t.GetLength(); ++i) if (t[i] != c) return false;
    return true;
}







static void EmitText(std::vector<Inline>& out, const CString& s)
{
    if (s.IsEmpty()) return;
    if (!out.empty() && out.back().kind == InlineKind::Text) {
        out.back().text += s;
    } else {
        Inline i; i.kind = InlineKind::Text; i.text = s; out.push_back(i);
    }
}



static bool TryEmphasis(const CString& s, int& i, std::vector<Inline>& out)
{
    int len = s.GetLength();
    TCHAR c = s[i];
    if (c != _T('*') && c != _T('_')) return false;
    int run = 0;
    while (i + run < len && s[i + run] == c) ++run;
    if (run > 3) run = 3;
    
    int j = i + run;
    int closer = -1;
    while (j < len) {
        if (s[j] == c) {
            int k = 0;
            while (j + k < len && s[j + k] == c) ++k;
            if (k >= run) { closer = j; break; }
            j += k;
        } else {
            ++j;
        }
    }
    if (closer < 0) return false;
    CString inner = s.Mid(i + run, closer - (i + run));
    Inline e;
    if (run == 1) e.kind = InlineKind::Italic;
    else if (run == 2) e.kind = InlineKind::Bold;
    else e.kind = InlineKind::BoldItalic;
    e.text = inner;
    out.push_back(e);
    i = closer + run;
    return true;
}

void CMarkdownParser::ParseInlines(const CString& lineIn, std::vector<Inline>& out)
{
    CString line = lineIn;

    
    bool hardBreak = false;
    if (line.GetLength() >= 2 &&
        line[line.GetLength() - 1] == _T(' ') &&
        line[line.GetLength() - 2] == _T(' ')) {
        hardBreak = true;
    }
    line = TrimRight(line);

    int i = 0;
    int len = line.GetLength();
    CString buf;
    auto flush = [&] { EmitText(out, buf); buf.Empty(); };

    while (i < len) {
        TCHAR c = line[i];

        
        if (c == _T('`')) {
            int j = line.Find(_T('`'), i + 1);
            if (j > i) {
                flush();
                Inline e; e.kind = InlineKind::Code; e.text = line.Mid(i + 1, j - i - 1);
                out.push_back(e);
                i = j + 1;
                continue;
            }
        }

        
        if (c == _T('!') && i + 1 < len && line[i + 1] == _T('[')) {
            int rb = line.Find(_T(']'), i + 2);
            if (rb > 0 && rb + 1 < len && line[rb + 1] == _T('(')) {
                int rp = line.Find(_T(')'), rb + 2);
                if (rp > 0) {
                    flush();
                    Inline e; e.kind = InlineKind::Image;
                    e.text = line.Mid(i + 2, rb - i - 2);
                    e.url  = line.Mid(rb + 2, rp - rb - 2);
                    out.push_back(e);
                    i = rp + 1;
                    continue;
                }
            }
        }

        
        if (c == _T('[')) {
            int rb = line.Find(_T(']'), i + 1);
            if (rb > 0 && rb + 1 < len && line[rb + 1] == _T('(')) {
                int rp = line.Find(_T(')'), rb + 2);
                if (rp > 0) {
                    flush();
                    Inline e; e.kind = InlineKind::Link;
                    e.text = line.Mid(i + 1, rb - i - 1);
                    e.url  = line.Mid(rb + 2, rp - rb - 2);
                    out.push_back(e);
                    i = rp + 1;
                    continue;
                }
            }
        }

        
        if (c == _T('*') || c == _T('_')) {
            
            int save = i;
            CString savedBuf = buf;
            flush();
            if (TryEmphasis(line, i, out)) continue;
            
            buf = savedBuf;
        }

        
        if (c == _T('\\') && i + 1 < len) {
            buf += line[i + 1];
            i += 2;
            continue;
        }

        buf += c;
        ++i;
    }
    flush();

    if (hardBreak) {
        Inline e; e.kind = InlineKind::LineBreak; out.push_back(e);
    }
}



std::vector<Block> CMarkdownParser::Parse(const CString& md)
{
    std::vector<Block> blocks;
    auto lines = SplitLines(md);

    int i = 0;
    int olCounter = 0; 

    while (i < (int)lines.size()) {
        CString ln = lines[i];
        CString tl = TrimLeft(ln);

        
        if (tl.GetLength() >= 3 && tl.Left(3) == _T("```")) {
            Block b; b.kind = BlockKind::CodeBlock;
            b.codeLang = TrimLeft(tl.Mid(3));
            ++i;
            CString code;
            while (i < (int)lines.size()) {
                CString cln = lines[i];
                CString ctl = TrimLeft(cln);
                if (ctl.GetLength() >= 3 && ctl.Left(3) == _T("```")) { ++i; break; }
                if (!code.IsEmpty()) code += _T("\n");
                code += cln;
                ++i;
            }
            b.codeText = code;
            blocks.push_back(b);
            olCounter = 0;
            continue;
        }

        
        if (TrimLeft(TrimRight(ln)).IsEmpty()) {
            ++i;
            olCounter = 0;
            continue;
        }

        
        if (IsHRule(tl)) {
            Block b; b.kind = BlockKind::HorizontalRule;
            blocks.push_back(b);
            ++i;
            olCounter = 0;
            continue;
        }

        
        if (!tl.IsEmpty() && tl[0] == _T('#')) {
            int n = CountLeading(tl, _T('#'));
            if (n >= 1 && n <= 6 && n < tl.GetLength() && tl[n] == _T(' ')) {
                Block b; b.kind = BlockKind::Heading; b.level = n;
                CString text = TrimRight(tl.Mid(n + 1));
                
                while (!text.IsEmpty() && text[text.GetLength() - 1] == _T('#'))
                    text.Delete(text.GetLength() - 1);
                ParseInlines(TrimRight(text), b.inlines);
                blocks.push_back(b);
                ++i;
                olCounter = 0;
                continue;
            }
        }

        
        if (!tl.IsEmpty() && tl[0] == _T('>')) {
            Block b; b.kind = BlockKind::Quote;
            CString text = tl.Mid(1);
            if (!text.IsEmpty() && text[0] == _T(' ')) text = text.Mid(1);
            
            CString full = text;
            ++i;
            while (i < (int)lines.size()) {
                CString nln = TrimLeft(lines[i]);
                if (nln.IsEmpty()) break;
                if (!nln.IsEmpty() && nln[0] == _T('>')) {
                    nln = nln.Mid(1);
                    if (!nln.IsEmpty() && nln[0] == _T(' ')) nln = nln.Mid(1);
                }
                full += _T(" "); full += nln;
                ++i;
            }
            ParseInlines(full, b.inlines);
            blocks.push_back(b);
            olCounter = 0;
            continue;
        }

        
        if (tl.GetLength() >= 2 &&
            (tl[0] == _T('-') || tl[0] == _T('*') || tl[0] == _T('+')) &&
            tl[1] == _T(' ')) {
            Block b; b.kind = BlockKind::ListItem; b.ordered = false;
            ParseInlines(TrimRight(tl.Mid(2)), b.inlines);
            blocks.push_back(b);
            ++i;
            olCounter = 0;
            continue;
        }

        
        {
            int k = 0;
            while (k < tl.GetLength() && tl[k] >= _T('0') && tl[k] <= _T('9')) ++k;
            if (k > 0 && k < tl.GetLength() && (tl[k] == _T('.') || tl[k] == _T(')')) &&
                k + 1 < tl.GetLength() && tl[k + 1] == _T(' ')) {
                Block b; b.kind = BlockKind::ListItem; b.ordered = true;
                b.listIndex = ++olCounter;
                ParseInlines(TrimRight(tl.Mid(k + 2)), b.inlines);
                blocks.push_back(b);
                ++i;
                continue;
            }
        }

        
        
        
        {
            Block b; b.kind = BlockKind::Paragraph;
            
            CString para = ln;
            ++i;
            while (i < (int)lines.size()) {
                CString nln = lines[i];
                CString ntl = TrimLeft(nln);
                if (TrimRight(ntl).IsEmpty()) break;
                if (ntl.GetLength() >= 3 && ntl.Left(3) == _T("```")) break;
                if (!ntl.IsEmpty() && ntl[0] == _T('#')) {
                    int n = CountLeading(ntl, _T('#'));
                    if (n >= 1 && n <= 6 && n < ntl.GetLength() && ntl[n] == _T(' ')) break;
                }
                if (IsHRule(ntl)) break;
                if (!ntl.IsEmpty() && ntl[0] == _T('>')) break;
                if (ntl.GetLength() >= 2 &&
                    (ntl[0] == _T('-') || ntl[0] == _T('*') || ntl[0] == _T('+')) &&
                    ntl[1] == _T(' ')) break;
                {
                    int k = 0;
                    while (k < ntl.GetLength() && ntl[k] >= _T('0') && ntl[k] <= _T('9')) ++k;
                    if (k > 0 && k < ntl.GetLength() && (ntl[k] == _T('.') || ntl[k] == _T(')')) &&
                        k + 1 < ntl.GetLength() && ntl[k + 1] == _T(' ')) break;
                }
                
                
                bool hardBreakPrev =
                    (para.GetLength() >= 2 &&
                     para[para.GetLength() - 1] == _T(' ') &&
                     para[para.GetLength() - 2] == _T(' '));
                
                para = TrimRight(para);
                para += hardBreakPrev ? _T("\n") : _T(" ");
                para += nln; 
                ++i;
            }
            
            
            int start = 0;
            for (int p = 0; p <= para.GetLength(); ++p) {
                if (p == para.GetLength() || para[p] == _T('\n')) {
                    CString seg = para.Mid(start, p - start);
                    ParseInlines(seg, b.inlines);
                    if (p < para.GetLength()) {
                        Inline lb; lb.kind = InlineKind::LineBreak;
                        b.inlines.push_back(lb);
                    }
                    start = p + 1;
                }
            }
            blocks.push_back(b);
            olCounter = 0;
        }
    }

    return blocks;
}

} 
