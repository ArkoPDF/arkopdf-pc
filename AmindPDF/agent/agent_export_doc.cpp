#include "pch.h"
#include "agent_export_doc.h"
#include "agent_export_util.h"
#include "agent_image_util.h"
#include "agent_zip.h"
#include "agent_text.h"

#include "providersdk/include/arkopdf/Text.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using namespace AgentExportUtil;

namespace
{

const int kMaxHeadingLevel = 6;

int _HeadingSize(int nLevel)
{
    switch (nLevel)
    {
    case 1: return 22;
    case 2: return 18;
    case 3: return 16;
    case 4: return 14;
    case 5: return 13;
    default: return 12;
    }
}

int _Level(const Json::Value& block)
{
    int n = JsInt(block, "level", 1);
    if (n < 1) n = 1;
    if (n > kMaxHeadingLevel) n = kMaxHeadingLevel;
    return n;
}

CString _Type(const Json::Value& block)
{
    CString cs = JsStr(block, "type", L"text");
    cs.MakeLower();
    if (cs.IsEmpty())
        cs = L"text";
    return cs;
}


void _NormalizeBlocks(const Json::Value& args, std::vector<Json::Value>& blocks)
{
    blocks.clear();

    const Json::Value& jsBlocks = args["blocks"];
    if (jsBlocks.isArray())
    {
        for (Json::ArrayIndex i = 0; i < jsBlocks.size(); ++i)
        {
            if (jsBlocks[i].isObject())
                blocks.push_back(jsBlocks[i]);
        }
    }
    else if (args.isMember("text") && args["text"].isString())
    {
        Json::Value block(Json::objectValue);
        block["type"] = "text";
        block["text"] = args["text"];
        blocks.push_back(block);
    }

    const CString csTitle = JsStr(args, "title");
    if (!csTitle.IsEmpty())
    {
        bool bAlready = false;
        if (!blocks.empty())
        {
            const CString csType = _Type(blocks[0]);
            const CString csText = JsStr(blocks[0], "text");
            bAlready = (csType == L"heading" && csText == csTitle);
        }
        if (!bAlready)
        {
            Json::Value title(Json::objectValue);
            title["type"] = "heading";
            title["text"] = (LPCSTR)_UnicodeToUtf8(csTitle);
            title["level"] = 1;
            blocks.insert(blocks.begin(), title);
        }
    }
}

std::vector<CString> _ListItems(const Json::Value& block)
{
    std::vector<CString> out;
    const Json::Value& items = block["items"];
    if (items.isArray())
    {
        for (Json::ArrayIndex i = 0; i < items.size(); ++i)
        {
            if (items[i].isString())
                out.push_back(Wide(items[i].asCString()));
            else if (items[i].isObject())
            {
                CString cs = JsStr(items[i], "text");
                if (cs.IsEmpty())
                    cs = JsonText(items[i]);
                out.push_back(cs);
            }
            else
            {
                out.push_back(JsonText(items[i]));
            }
        }
    }
    else if (block.isMember("text") && block["text"].isString())
    {
        CString csAll = JsStr(block, "text");
        int nStart = 0;
        while (nStart <= csAll.GetLength())
        {
            int nEnd = csAll.Find(L'\n', nStart);
            CString csLine = (nEnd < 0) ? csAll.Mid(nStart)
                                       : csAll.Mid(nStart, nEnd - nStart);
            csLine.TrimRight(L"\r");
            if (!csLine.IsEmpty())
                out.push_back(csLine);
            if (nEnd < 0)
                break;
            nStart = nEnd + 1;
        }
    }
    return out;
}

int _TableColumns(const Json::Value& block)
{
    int nCols = 0;
    const Json::Value& headers = block["headers"];
    if (headers.isArray())
        nCols = (std::max)(nCols, (int)headers.size());
    const Json::Value& rows = block["rows"];
    if (rows.isArray())
    {
        for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
        {
            if (rows[r].isArray())
                nCols = (std::max)(nCols, (int)rows[r].size());
        }
    }
    return nCols;
}

CString _HeaderCell(const Json::Value& headers, int c)
{
    if (c < 0 || c >= (int)headers.size())
        return CString();
    return JsonText(headers[c]);
}

CString _RowCell(const Json::Value& row, int c)
{
    if (c < 0 || c >= (int)row.size())
        return CString();
    return JsonText(row[c]);
}

std::string _HtmlText(const CString& csIn)
{
    const std::string s = U8(csIn);
    std::string out;
    std::string segment;
    for (size_t i = 0; i < s.size(); ++i)
    {
        const char c = s[i];
        if (c == '\r' || c == '\n')
        {
            if (c == '\r' && i + 1 < s.size() && s[i + 1] == '\n')
                ++i;
            out += XmlEscape(segment, false);
            out += "<br>";
            segment.clear();
        }
        else
        {
            segment += c;
        }
    }
    out += XmlEscape(segment, false);
    return out;
}

CString _ImageMime(const CString& csPath)
{
    const CString csExt = FileExt(csPath);
    CString e = csExt;
    e.MakeLower();
    if (e == L".png")  return CString(L"image/png");
    if (e == L".jpg" || e == L".jpeg") return CString(L"image/jpeg");
    if (e == L".gif")  return CString(L"image/gif");
    if (e == L".webp") return CString(L"image/webp");
    if (e == L".bmp")  return CString(L"image/bmp");
    if (e == L".tif" || e == L".tiff") return CString(L"image/tiff");
    if (e == L".svg")  return CString(L"image/svg+xml");
    return CString();
}





std::string _BuildTxt(const std::vector<Json::Value>& blocks)
{
    std::string out;
    for (size_t i = 0; i < blocks.size(); ++i)
    {
        const Json::Value& b = blocks[i];
        const CString csType = _Type(b);

        if (csType == L"heading" || csType == L"title")
        {
            out += U8(JsStr(b, "text")) + "\n\n";
        }
        else if (csType == L"text")
        {
            out += U8(JsStr(b, "text")) + "\n\n";
        }
        else if (csType == L"list")
        {
            const std::vector<CString> items = _ListItems(b);
            const bool bOrdered = JsBool(b, "ordered", false);
            for (size_t k = 0; k < items.size(); ++k)
            {
                char szNum[32];
                sprintf_s(szNum, sizeof(szNum), "%d. ", (int)k + 1);
                out += bOrdered ? szNum : "- ";
                out += U8(items[k]) + "\n";
            }
            out += "\n";
        }
        else if (csType == L"table")
        {
            const int nCols = _TableColumns(b);
            const Json::Value& headers = b["headers"];
            if (headers.isArray() && headers.size() > 0)
            {
                for (int c = 0; c < nCols; ++c)
                {
                    if (c > 0) out += "\t";
                    out += U8(_HeaderCell(headers, c));
                }
                out += "\n";
            }
            const Json::Value& rows = b["rows"];
            if (rows.isArray())
            {
                for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
                {
                    if (!rows[r].isArray()) continue;
                    for (int c = 0; c < nCols; ++c)
                    {
                        if (c > 0) out += "\t";
                        out += U8(_RowCell(rows[r], c));
                    }
                    out += "\n";
                }
            }
            out += "\n";
        }
        else if (csType == L"image")
        {
            out += "[image: " + U8(JsStr(b, "path")) + "]\n\n";
        }
        else if (csType == L"pagebreak")
        {
            out += "\f\n";
        }
        else if (csType == L"spacer")
        {
            out += "\n";
        }
    }
    return out;
}

std::string _BuildMd(const std::vector<Json::Value>& blocks)
{
    std::string out;
    for (size_t i = 0; i < blocks.size(); ++i)
    {
        const Json::Value& b = blocks[i];
        const CString csType = _Type(b);

        if (csType == L"heading" || csType == L"title")
        {
            const int nLevel = _Level(b);
            out += std::string((size_t)nLevel, '#') + " " + U8(JsStr(b, "text")) + "\n\n";
        }
        else if (csType == L"text")
        {
            out += U8(JsStr(b, "text")) + "\n\n";
        }
        else if (csType == L"list")
        {
            const std::vector<CString> items = _ListItems(b);
            const bool bOrdered = JsBool(b, "ordered", false);
            for (size_t k = 0; k < items.size(); ++k)
            {
                char szNum[32];
                sprintf_s(szNum, sizeof(szNum), "%d. ", (int)k + 1);
                out += bOrdered ? szNum : "- ";
                out += U8(items[k]) + "\n";
            }
            out += "\n";
        }
        else if (csType == L"table")
        {
            const int nCols = _TableColumns(b);
            if (nCols <= 0)
                continue;
            const Json::Value& headers = b["headers"];
            out += "|";
            for (int c = 0; c < nCols; ++c)
                out += " " + MdEscape(U8(_HeaderCell(headers, c))) + " |";
            out += "\n|";
            for (int c = 0; c < nCols; ++c)
                out += " --- |";
            out += "\n";

            const Json::Value& rows = b["rows"];
            if (rows.isArray())
            {
                for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
                {
                    if (!rows[r].isArray()) continue;
                    out += "|";
                    for (int c = 0; c < nCols; ++c)
                        out += " " + MdEscape(U8(_RowCell(rows[r], c))) + " |";
                    out += "\n";
                }
            }
            out += "\n";
        }
        else if (csType == L"image")
        {
            CString csAlt = JsStr(b, "alt", L"image");
            CString csPath = JsStr(b, "path");
            out += "![" + U8(csAlt) + "](<" + U8(csPath) + ">)\n\n";
        }
        else if (csType == L"pagebreak")
        {
            out += "---\n\n";
        }
        else if (csType == L"spacer")
        {
            out += "\n";
        }
    }
    return out;
}

bool _HtmlImageSrc(const CString& csPath, AgentToolResult& out, std::string& src)
{
    const CString csMime = _ImageMime(csPath);
    if (csMime.IsEmpty() || !IsExisting(csPath))
    {
        src = U8(csPath);
        return false;
    }

    std::vector<unsigned char> bytes;
    CString csErr;
    if (!ReadFileBytes(csPath, bytes, csErr) || bytes.empty() || bytes.size() > 20u * 1024u * 1024u)
    {
        src = U8(csPath);
        out.warnings.push_back(AGENT_TXT(L"图片过大或无法读取，HTML 中改为引用原路径。",
                                         L"Image is too large or unreadable; HTML references the original path."));
        return false;
    }

    src = "data:" + U8(csMime) + ";base64," + Base64Encode(bytes);
    return true;
}

std::string _BuildHtml(const Json::Value& args, const std::vector<Json::Value>& blocks,
                       AgentToolResult& out)
{
    const CString csTitle = JsStr(args, "title");
    const CString csAuthor = JsStr(args, "author");
    const CString csLang = JsStr(args, "language", L"zh-CN");
    const CString csEncLabel = EncLabel(JsStr(args, "encoding"));

    std::string html;
    html += "<!DOCTYPE html>\n<html lang=\"";
    html += XmlEscape(U8(csLang), true);
    html += "\">\n<head>\n<meta charset=\"";
    html += U8(csEncLabel);
    html += "\">\n<title>";
    html += XmlEscape(U8(csTitle.IsEmpty() ? CString(L"Document") : csTitle), false);
    html += "</title>\n";
    if (!csAuthor.IsEmpty())
    {
        html += "<meta name=\"author\" content=\"";
        html += XmlEscape(U8(csAuthor), true);
        html += "\">\n";
    }
    html += "<style>\n"
            "body{font-family:-apple-system,'Segoe UI','Microsoft YaHei',Arial,sans-serif;"
            "max-width:820px;margin:32px auto;padding:0 20px;color:#222;line-height:1.65;}\n"
            "h1,h2,h3,h4,h5,h6{color:#1f4e79;line-height:1.3;margin:1.2em 0 .5em;}\n"
            "table{border-collapse:collapse;width:100%;font-size:14px;margin:12px 0;}\n"
            "th,td{border:1px solid #d0d0d0;padding:6px 10px;text-align:left;vertical-align:top;}\n"
            "th{background:#f5f5f5;font-weight:600;}\n"
            "hr.pb{page-break-after:always;border:0;}\n"
            "img{max-width:100%;height:auto;}\n"
            "</style>\n</head>\n<body>\n";

    for (size_t i = 0; i < blocks.size(); ++i)
    {
        const Json::Value& b = blocks[i];
        const CString csType = _Type(b);

        if (csType == L"heading" || csType == L"title")
        {
            const int nLevel = _Level(b);
            char szTag[8];
            sprintf_s(szTag, sizeof(szTag), "h%d", nLevel);
            html += "<" + std::string(szTag) + ">";
            html += _HtmlText(JsStr(b, "text"));
            html += "</" + std::string(szTag) + ">\n";
        }
        else if (csType == L"text")
        {
            html += "<p>";
            html += _HtmlText(JsStr(b, "text"));
            html += "</p>\n";
        }
        else if (csType == L"list")
        {
            const std::vector<CString> items = _ListItems(b);
            const bool bOrdered = JsBool(b, "ordered", false);
            html += bOrdered ? "<ol>\n" : "<ul>\n";
            for (size_t k = 0; k < items.size(); ++k)
                html += "<li>" + _HtmlText(items[k]) + "</li>\n";
            html += bOrdered ? "</ol>\n" : "</ul>\n";
        }
        else if (csType == L"table")
        {
            const int nCols = _TableColumns(b);
            if (nCols <= 0)
                continue;
            const Json::Value& headers = b["headers"];
            html += "<table>\n";
            if (headers.isArray() && headers.size() > 0)
            {
                html += "<thead><tr>";
                for (int c = 0; c < nCols; ++c)
                    html += "<th>" + _HtmlText(_HeaderCell(headers, c)) + "</th>";
                html += "</tr></thead>\n";
            }
            html += "<tbody>\n";
            const Json::Value& rows = b["rows"];
            if (rows.isArray())
            {
                for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
                {
                    if (!rows[r].isArray()) continue;
                    html += "<tr>";
                    for (int c = 0; c < nCols; ++c)
                        html += "<td>" + _HtmlText(_RowCell(rows[r], c)) + "</td>";
                    html += "</tr>\n";
                }
            }
            html += "</tbody>\n</table>\n";
        }
        else if (csType == L"image")
        {
            CString csPath = JsStr(b, "path");
            CString csAlt = JsStr(b, "alt", L"image");
            std::string src;
            _HtmlImageSrc(csPath, out, src);
            html += "<p><img alt=\"" + XmlEscape(U8(csAlt), true) + "\" src=\"" +
                    XmlEscape(src, true) + "\"></p>\n";
        }
        else if (csType == L"pagebreak")
        {
            html += "<hr class=\"pb\">\n";
        }
        else if (csType == L"spacer")
        {
            html += "<div style=\"height:12px\"></div>\n";
        }
    }

    html += "</body>\n</html>\n";
    return html;
}





std::string _DocxColor(const Json::Value& block)
{
    const CString cs = JsStr(block, "color");
    if (cs.IsEmpty())
        return std::string();

    CString v = cs;
    v.Trim();
    if (v.Left(1) == L"#")
        v = v.Mid(1);
    else if (v.Left(2).CompareNoCase(L"0x") == 0)
        v = v.Mid(2);

    bool bHex = v.GetLength() == 6;
    for (int i = 0; bHex && i < v.GetLength(); ++i)
    {
        if (!iswxdigit(v[i]))
            bHex = false;
    }
    if (bHex)
        return U8(v);

    struct Named { LPCWSTR name; LPCWSTR hex; };
    static const Named s_named[] = {
        { L"black", L"000000" }, { L"white", L"FFFFFF" }, { L"red", L"FF0000" },
        { L"green", L"008000" }, { L"blue", L"0000FF" }, { L"yellow", L"FFFF00" },
        { L"gray", L"808080" },  { L"grey", L"808080" },  { L"orange", L"FFA500" },
        { L"purple", L"800080" },
    };
    for (size_t i = 0; i < sizeof(s_named) / sizeof(s_named[0]); ++i)
    {
        if (v.CompareNoCase(s_named[i].name) == 0)
            return U8(CString(s_named[i].hex));
    }
    return std::string();
}

std::string _DocxRuns(const CString& csText, bool bBold, bool bItalic,
                      bool bHasSize, int nSizeHalf, const std::string& color)
{
    std::string out;
    int nStart = 0;
    while (nStart <= csText.GetLength())
    {
        int nEnd = csText.Find(L'\n', nStart);
        CString csLine = (nEnd < 0) ? csText.Mid(nStart)
                                    : csText.Mid(nStart, nEnd - nStart);
        csLine.TrimRight(L"\r");

        std::string rpr;
        if (bBold)   rpr += "<w:b/>";
        if (bItalic) rpr += "<w:i/>";
        if (!color.empty()) rpr += "<w:color w:val=\"" + color + "\"/>";
        if (bHasSize && nSizeHalf > 0)
        {
            rpr += "<w:sz w:val=\"" + std::to_string(nSizeHalf) + "\"/>";
            rpr += "<w:szCs w:val=\"" + std::to_string(nSizeHalf) + "\"/>";
        }

        out += "<w:r>";
        if (!rpr.empty())
            out += "<w:rPr>" + rpr + "</w:rPr>";
        out += "<w:t xml:space=\"preserve\">" + XmlEscape(U8(csLine), false) + "</w:t>";
        out += "</w:r>";

        if (nEnd < 0)
            break;
        out += "<w:r><w:br/></w:r>";
        nStart = nEnd + 1;
    }
    return out;
}

std::string _DocxParagraph(const CString& csText, const std::string& style,
                           bool bBold, bool bItalic, bool bHasSize, int nSizeHalf,
                           const std::string& color)
{
    std::string p = "<w:p>";
    if (!style.empty())
        p += "<w:pPr><w:pStyle w:val=\"" + style + "\"/></w:pPr>";
    p += _DocxRuns(csText, bBold, bItalic, bHasSize, nSizeHalf, color);
    p += "</w:p>";
    return p;
}

std::string _DocxHyperlink(const CString& csText, const std::string& url, int nRid)
{
    
    const std::string id = "rId" + std::to_string(100 + nRid);
    std::string p = "<w:p><w:hyperlink r:id=\"" + id + "\">";
    p += _DocxRuns(csText, false, false, false, 0, std::string("0563C1"));
    p += "</w:hyperlink></w:p>";
    (void)url;
    return p;
}

std::string _DocxTable(const Json::Value& block)
{
    const int nCols = _TableColumns(block);
    if (nCols <= 0)
        return std::string();

    const Json::Value& headers = block["headers"];
    const Json::Value& rows = block["rows"];

    std::string t;
    t += "<w:tbl>";
    t += "<w:tblPr><w:tblW w:w=\"0\" w:type=\"auto\"/><w:tblBorders>";
    const char* sides[] = { "top", "left", "bottom", "right", "insideH", "insideV" };
    for (int i = 0; i < 6; ++i)
    {
        t += "<w:" + std::string(sides[i]) +
             " w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"D0D0D0\"/>";
    }
    t += "</w:tblBorders></w:tblPr>";

    if (headers.isArray() && headers.size() > 0)
    {
        t += "<w:tr>";
        for (int c = 0; c < nCols; ++c)
        {
            t += "<w:tc><w:tcPr><w:tcW w:w=\"0\" w:type=\"auto\"/></w:tcPr>";
            t += _DocxParagraph(_HeaderCell(headers, c), std::string(), true, false, false, 0, std::string());
            t += "</w:tc>";
        }
        t += "</w:tr>";
    }

    if (rows.isArray())
    {
        for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
        {
            if (!rows[r].isArray()) continue;
            t += "<w:tr>";
            for (int c = 0; c < nCols; ++c)
            {
                t += "<w:tc><w:tcPr><w:tcW w:w=\"0\" w:type=\"auto\"/></w:tcPr>";
                t += _DocxParagraph(_RowCell(rows[r], c), std::string(), false, false, false, 0, std::string());
                t += "</w:tc>";
            }
            t += "</w:tr>";
        }
    }

    t += "</w:tbl>";
    return t;
}

std::string _DocxStylesXml()
{
    std::string s;
    s += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    s += "<w:styles xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\">";
    s += "<w:docDefaults><w:rPrDefault><w:rPr>"
         "<w:rFonts w:ascii=\"Calibri\" w:hAnsi=\"Calibri\" w:eastAsia=\"Microsoft YaHei\"/>"
         "<w:sz w:val=\"22\"/><w:szCs w:val=\"22\"/>"
         "</w:rPr></w:rPrDefault>"
         "<w:pPrDefault><w:pPr><w:spacing w:after=\"120\" w:line=\"276\" w:lineRule=\"auto\"/></w:pPr></w:pPrDefault>"
         "</w:docDefaults>";
    s += "<w:style w:type=\"paragraph\" w:default=\"1\" w:styleId=\"Normal\">"
         "<w:name w:val=\"Normal\"/><w:qFormat/></w:style>";

    const int sizes[] = { 0, 32, 28, 26, 24, 22, 22 };
    for (int level = 1; level <= kMaxHeadingLevel; ++level)
    {
        const std::string id = "Heading" + std::to_string(level);
        s += "<w:style w:type=\"paragraph\" w:styleId=\"" + id + "\">"
             "<w:name w:val=\"heading " + std::to_string(level) + "\"/>"
             "<w:basedOn w:val=\"Normal\"/><w:next w:val=\"Normal\"/><w:qFormat/>"
             "<w:pPr><w:keepNext/><w:spacing w:before=\"240\" w:after=\"120\"/></w:pPr>"
             "<w:rPr><w:b/><w:color w:val=\"1F4E79\"/>"
             "<w:sz w:val=\"" + std::to_string(sizes[level]) + "\"/>"
             "<w:szCs w:val=\"" + std::to_string(sizes[level]) + "\"/>"
             "</w:rPr></w:style>";
    }

    s += "</w:styles>\n";
    return s;
}

std::string _DocxBuild(const Json::Value& args, const std::vector<Json::Value>& blocks,
                       AgentToolResult& out,
                       std::vector<std::pair<std::string, std::string> >& links)
{
    std::string body;

    for (size_t i = 0; i < blocks.size(); ++i)
    {
        const Json::Value& b = blocks[i];
        const CString csType = _Type(b);
        const bool bBold = JsBool(b, "bold", false);
        const bool bItalic = JsBool(b, "italic", false);
        const bool bHasSize = b.isMember("size") && b["size"].isNumeric();
        const int nSizeHalf = bHasSize ? (int)std::lround(JsDouble(b, "size", 12.0) * 2.0) : 0;
        const std::string color = _DocxColor(b);

        if (csType == L"heading" || csType == L"title")
        {
            const int nLevel = _Level(b);
            const std::string style = "Heading" + std::to_string(nLevel);
            body += _DocxParagraph(JsStr(b, "text"), style, false, false, false, 0, std::string());
        }
        else if (csType == L"text")
        {
            body += _DocxParagraph(JsStr(b, "text"), std::string(), bBold, bItalic,
                                   bHasSize, nSizeHalf, color);
        }
        else if (csType == L"list")
        {
            const std::vector<CString> items = _ListItems(b);
            const bool bOrdered = JsBool(b, "ordered", false);
            for (size_t k = 0; k < items.size(); ++k)
            {
                CString csLine;
                if (bOrdered)
                    csLine.Format(L"%d. %s", (int)k + 1, (LPCWSTR)items[k]);
                else
                    csLine = CString(L"\u2022 ") + items[k];
                body += _DocxParagraph(csLine, std::string(), false, false, false, 0, std::string());
            }
        }
        else if (csType == L"link")
        {
            const CString csText = JsStr(b, "text");
            const CString csUrl = JsStr(b, "url");
            if (!csUrl.IsEmpty())
            {
                const int nRid = (int)links.size();
                links.push_back(std::make_pair(U8(csUrl), U8(csText)));
                body += _DocxHyperlink(csText, U8(csUrl), nRid);
            }
        }
        else if (csType == L"table")
        {
            body += _DocxTable(b);
            body += _DocxParagraph(CString(), std::string(), false, false, false, 0, std::string());
        }
        else if (csType == L"image")
        {
            out.warnings.push_back(AGENT_TXT(L"docx 暂不嵌入图片，已跳过 image 块。",
                                             L"docx image embedding is not implemented yet; image block skipped."));
        }
        else if (csType == L"pagebreak")
        {
            body += "<w:p><w:r><w:br w:type=\"page\"/></w:r></w:p>";
        }
        else if (csType == L"spacer")
        {
            body += _DocxParagraph(CString(), std::string(), false, false, false, 0, std::string());
        }
    }

    std::string document;
    document += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    document += "<w:document xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\">";
    document += "<w:body>";
    document += body;
    document += "<w:sectPr><w:pgSz w:w=\"11906\" w:h=\"16838\"/>"
                "<w:pgMar w:top=\"1440\" w:right=\"1440\" w:bottom=\"1440\" w:left=\"1440\" "
                "w:header=\"708\" w:footer=\"708\" w:gutter=\"0\"/></w:sectPr>";
    document += "</w:body></w:document>\n";

    const CString csTitle = JsStr(args, "title");
    const CString csAuthor = JsStr(args, "author");
    const CString csLang = JsStr(args, "language", L"zh-CN");

    SYSTEMTIME st;
    GetLocalTime(&st);
    char szNow[64];
    sprintf_s(szNow, sizeof(szNow), "%04d-%02d-%02dT%02d:%02d:%02dZ",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

    std::string core;
    core += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    core += "<cp:coreProperties "
            "xmlns:cp=\"http://schemas.openxmlformats.org/package/2006/metadata/core-properties\" "
            "xmlns:dc=\"http://purl.org/dc/elements/1.1/\" "
            "xmlns:dcterms=\"http://purl.org/dc/terms/\" "
            "xmlns:dcmitype=\"http://purl.org/dc/dcmitype/\" "
            "xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">";
    core += "<dc:title>" + XmlEscape(U8(csTitle), false) + "</dc:title>";
    core += "<dc:creator>" + XmlEscape(U8(csAuthor), false) + "</dc:creator>";
    core += "<cp:lastModifiedBy>ArkoPDF</cp:lastModifiedBy>";
    core += "<dc:language>" + XmlEscape(U8(csLang), false) + "</dc:language>";
    core += "<dcterms:created xsi:type=\"dcterms:W3CDTF\">" + std::string(szNow) + "</dcterms:created>";
    core += "<dcterms:modified xsi:type=\"dcterms:W3CDTF\">" + std::string(szNow) + "</dcterms:modified>";
    core += "</cp:coreProperties>\n";

    std::string app;
    app += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    app += "<Properties xmlns=\"http://schemas.openxmlformats.org/officeDocument/2006/extended-properties\" "
           "xmlns:vt=\"http://schemas.openxmlformats.org/officeDocument/2006/docPropsVTypes\">"
           "<Application>ArkoPDF</Application><AppVersion>1.0</AppVersion></Properties>\n";

    std::string contentTypes;
    contentTypes += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    contentTypes += "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
                    "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
                    "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
                    "<Override PartName=\"/word/document.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml\"/>"
                    "<Override PartName=\"/word/styles.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.wordprocessingml.styles+xml\"/>"
                    "<Override PartName=\"/docProps/core.xml\" ContentType=\"application/vnd.openxmlformats-package.core-properties+xml\"/>"
                    "<Override PartName=\"/docProps/app.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.extended-properties+xml\"/>"
                    "</Types>\n";

    std::string rootRels;
    rootRels += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    rootRels += "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
                "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"word/document.xml\"/>"
                "<Relationship Id=\"rId2\" Type=\"http://schemas.openxmlformats.org/package/2006/relationships/metadata/core-properties\" Target=\"docProps/core.xml\"/>"
                "<Relationship Id=\"rId3\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/extended-properties\" Target=\"docProps/app.xml\"/>"
                "</Relationships>\n";

    std::string docRels;
    docRels += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    docRels += "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
               "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" Target=\"styles.xml\"/>";
    for (size_t i = 0; i < links.size(); ++i)
    {
        docRels += "<Relationship Id=\"rId" + std::to_string(100 + i) +
                   "\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/hyperlink\" Target=\"" +
                   XmlEscape(links[i].first, true) + "\" TargetMode=\"External\"/>";
    }
    docRels += "</Relationships>\n";

    std::vector<AgentZip::Entry> entries;
    entries.push_back(AgentZip::Entry("[Content_Types].xml", contentTypes));
    entries.push_back(AgentZip::Entry("_rels/.rels", rootRels));
    entries.push_back(AgentZip::Entry("word/document.xml", document));
    entries.push_back(AgentZip::Entry("word/styles.xml", _DocxStylesXml()));
    entries.push_back(AgentZip::Entry("word/_rels/document.xml.rels", docRels));
    entries.push_back(AgentZip::Entry("docProps/core.xml", core));
    entries.push_back(AgentZip::Entry("docProps/app.xml", app));

    const std::vector<unsigned char> zip = AgentZip::BuildStored(entries);
    return std::string((const char*)zip.data(), zip.size());
}





std::string _BuildRtf(const Json::Value& , const std::vector<Json::Value>& blocks)
{
    std::string out = "{\\rtf1\\ansi\\ansicpg936\\deff0\\uc1\r\n";
    out += "{\\fonttbl{\\f0\\fnil\\fcharset0 Calibri;}"
           "{\\f1\\fnil\\fcharset134 Microsoft YaHei;}}\r\n";
    out += "\\viewkind4\r\n";

    for (size_t i = 0; i < blocks.size(); ++i)
    {
        const Json::Value& b = blocks[i];
        const CString csType = _Type(b);
        const bool bBold = JsBool(b, "bold", false);
        const bool bItalic = JsBool(b, "italic", false);
        const int nSize = b.isMember("size") && b["size"].isNumeric()
            ? (int)std::lround(JsDouble(b, "size", 12.0) * 2.0) : 24;

        if (csType == L"heading" || csType == L"title")
        {
            const int nLevel = _Level(b);
            const int nHeadingSize = _HeadingSize(nLevel) * 2;
            out += "\\pard\\sb240\\sa120\\b\\fs" + std::to_string(nHeadingSize) + " " +
                   RtfEscape(JsStr(b, "text")) + "\\par\r\n";
            out += "\\pard\\b0\\fs24\r\n";
        }
        else if (csType == L"text")
        {
            out += "\\pard\\sa120\\fs" + std::to_string(nSize) + " ";
            if (bBold)   out += "\\b ";
            if (bItalic) out += "\\i ";
            out += RtfEscape(JsStr(b, "text"));
            out += "\\par\r\n";
            if (bBold)   out += "\\b0 ";
            if (bItalic) out += "\\i0 ";
        }
        else if (csType == L"list")
        {
            const std::vector<CString> items = _ListItems(b);
            const bool bOrdered = JsBool(b, "ordered", false);
            for (size_t k = 0; k < items.size(); ++k)
            {
                out += "\\pard\\fi-360\\li720\\sa60 ";
                if (bOrdered)
                    out += std::to_string((int)k + 1) + ". ";
                else
                    out += "\\bullet  ";
                out += RtfEscape(items[k]) + "\\par\r\n";
            }
        }
        else if (csType == L"table")
        {
            const int nCols = _TableColumns(b);
            const Json::Value& headers = b["headers"];
            if (headers.isArray() && headers.size() > 0)
            {
                out += "\\pard\\b ";
                for (int c = 0; c < nCols; ++c)
                {
                    if (c > 0) out += "\\tab ";
                    out += RtfEscape(_HeaderCell(headers, c));
                }
                out += "\\b0\\par\r\n";
            }
            const Json::Value& rows = b["rows"];
            if (rows.isArray())
            {
                for (Json::ArrayIndex r = 0; r < rows.size(); ++r)
                {
                    if (!rows[r].isArray()) continue;
                    out += "\\pard ";
                    for (int c = 0; c < nCols; ++c)
                    {
                        if (c > 0) out += "\\tab ";
                        out += RtfEscape(_RowCell(rows[r], c));
                    }
                    out += "\\par\r\n";
                }
            }
            out += "\\pard\\par\r\n";
        }
        else if (csType == L"image")
        {
            out += "\\pard\\i [image: " + RtfEscape(JsStr(b, "path")) + "]\\i0\\par\r\n";
        }
        else if (csType == L"pagebreak")
        {
            out += "\\page\r\n";
        }
        else if (csType == L"spacer")
        {
            out += "\\pard\\par\r\n";
        }
    }

    out += "}\r\n";
    return out;
}





CString _TempJpegPath()
{
    wchar_t szTemp[MAX_PATH];
    if (GetTempPathW(MAX_PATH, szTemp) == 0)
        return CString();
    static LONG s_nSeq = 0;
    CString cs;
    cs.Format(L"%sarkopdf_doc_%lu_%ld.jpg", szTemp,
              (unsigned long)GetCurrentProcessId(), InterlockedIncrement(&s_nSeq));
    return cs;
}

bool _BuildPdf(const Json::Value& args, const std::vector<Json::Value>& blocks,
               const CString& csOutput, AgentToolResult& out)
{
    IAgentTool* pCreate = CAgentToolRegistry::Instance().Find("create_pdf");
    if (pCreate == NULL)
    {
        out.ok = false;
        out.errorCode = "internal";
        out.errorMessage = AGENT_TXT(L"create_pdf 工具未注册。", L"create_pdf is not registered.");
        return false;
    }

    Json::Value createArgs(Json::objectValue);
    createArgs["outputPath"] = (LPCSTR)_UnicodeToUtf8(csOutput);
    createArgs["overwrite"] = true;
    if (args.isMember("pageSize"))
        createArgs["pageSize"] = args["pageSize"];
    createArgs["blocks"] = Json::Value(Json::arrayValue);

    std::vector<CString> arrTemp;
    bool bOk = true;

    for (size_t i = 0; i < blocks.size() && bOk; ++i)
    {
        const Json::Value& b = blocks[i];
        const CString csType = _Type(b);

        if (csType == L"heading" || csType == L"title")
        {
            Json::Value nb(Json::objectValue);
            nb["type"] = "heading";
            nb["text"] = b["text"];
            nb["size"] = _HeadingSize(_Level(b));
            createArgs["blocks"].append(nb);
        }
        else if (csType == L"text")
        {
            Json::Value nb(Json::objectValue);
            nb["type"] = "text";
            nb["text"] = b["text"];
            if (b.isMember("size"))   nb["size"] = b["size"];
            if (b.isMember("bold"))   nb["bold"] = b["bold"];
            if (b.isMember("italic")) nb["italic"] = b["italic"];
            if (b.isMember("color"))  nb["color"] = b["color"];
            if (b.isMember("font"))   nb["font"] = b["font"];
            createArgs["blocks"].append(nb);
        }
        else if (csType == L"list")
        {
            const std::vector<CString> items = _ListItems(b);
            const bool bOrdered = JsBool(b, "ordered", false);
            CString csAll;
            for (size_t k = 0; k < items.size(); ++k)
            {
                if (!csAll.IsEmpty())
                    csAll += L"\n";
                if (bOrdered)
                {
                    CString csPrefix;
                    csPrefix.Format(L"%d. ", (int)k + 1);
                    csAll += csPrefix;
                }
                else
                {
                    csAll += L"\u2022 ";
                }
                csAll += items[k];
            }
            Json::Value nb(Json::objectValue);
            nb["type"] = "text";
            nb["text"] = (LPCSTR)_UnicodeToUtf8(csAll);
            createArgs["blocks"].append(nb);
        }
        else if (csType == L"table")
        {
            Json::Value nb(Json::objectValue);
            nb["type"] = "table";
            if (b.isMember("headers")) nb["headers"] = b["headers"];
            if (b.isMember("rows"))    nb["rows"] = b["rows"];
            if (b.isMember("size"))    nb["size"] = b["size"];
            createArgs["blocks"].append(nb);
        }
        else if (csType == L"image")
        {
            CString csPath = JsStr(b, "path");
            const CString csExt = FileExt(csPath);
            if (!IsExisting(csPath))
            {
                out.warnings.push_back(AGENT_TXT(L"图片不存在，已跳过。", L"Image does not exist; skipped."));
                continue;
            }

            if (csExt.CompareNoCase(L".jpg") != 0 && csExt.CompareNoCase(L".jpeg") != 0)
            {
                const CString csTmp = _TempJpegPath();
                CString csErr;
                if (!AgentImage::ConvertImage(csPath, csTmp, L"jpeg", 90, csErr))
                {
                    out.warnings.push_back(AGENT_TXT(L"图片转换为 JPEG 失败，已跳过。",
                                                    L"Could not convert the image to JPEG; skipped."));
                    continue;
                }
                arrTemp.push_back(csTmp);
                csPath = csTmp;
            }

            Json::Value nb(Json::objectValue);
            nb["type"] = "image";
            nb["path"] = (LPCSTR)_UnicodeToUtf8(csPath);
            if (b.isMember("width"))  nb["width"] = b["width"];
            if (b.isMember("height")) nb["height"] = b["height"];
            createArgs["blocks"].append(nb);
        }
        else if (csType == L"pagebreak")
        {
            Json::Value nb(Json::objectValue);
            nb["type"] = "pageBreak";
            createArgs["blocks"].append(nb);
        }
        else if (csType == L"spacer")
        {
            Json::Value nb(Json::objectValue);
            nb["type"] = "spacer";
            nb["height"] = JsDouble(b, "height", 12.0);
            createArgs["blocks"].append(nb);
        }
    }

    AgentToolResult sub;
    const bool bRun = pCreate->Execute(createArgs, sub);
    bOk = bRun && sub.ok;

    for (size_t i = 0; i < arrTemp.size(); ++i)
        DeleteFileW(arrTemp[i]);

    if (!bOk)
    {
        out.ok = false;
        out.errorCode = sub.errorCode.IsEmpty() ? CString(L"internal") : sub.errorCode;
        out.errorMessage = sub.errorMessage.IsEmpty()
            ? AGENT_TXT(L"生成 PDF 失败。", L"Failed to build the PDF.") : sub.errorMessage;
        return false;
    }

    out.ok = true;
    out.data = sub.data;
    out.data["format"] = "pdf";
    for (size_t i = 0; i < sub.warnings.size(); ++i)
        out.warnings.push_back(sub.warnings[i]);
    return true;
}

} 

namespace AgentExportDoc
{

bool Export(const Json::Value& args, AgentToolResult& out)
{
    CString csOutput = JsStr(args, "outputPath");
    if (csOutput.IsEmpty())
    {
        out.ok = false;
        out.errorCode = "invalid_args";
        out.errorMessage = AGENT_TXT(L"export_document 需要 outputPath。",
                                     L"export_document requires outputPath.");
        return false;
    }

    bool bOutIsDir = false;
    CString csOutWarn;
    csOutput = NormalizeUserOutput(csOutput, bOutIsDir, csOutWarn);
    if (!csOutWarn.IsEmpty())
        out.warnings.push_back(csOutWarn);

    CString csFormat = NormFormat(JsStr(args, "format"));
    if (csFormat.IsEmpty() && !bOutIsDir)
        csFormat = FormatFromExt(FileExt(csOutput));
    if (csFormat.IsEmpty())
    {
        out.ok = false;
        out.errorCode = "unknown_format";
        out.errorMessage = AGENT_TXT(L"无法从后缀判断文档格式；请显式提供 format。",
                                     L"Could not infer the document format from the extension; provide format explicitly.");
        return false;
    }
    if (!IsDocFormat(csFormat))
    {
        out.ok = false;
        out.errorCode = "unsupported_format";
        out.errorMessage = AGENT_TXT(L"暂不支持的文档格式。", L"Document format is not supported.");
        return false;
    }

    std::vector<Json::Value> blocks;
    _NormalizeBlocks(args, blocks);
    if (blocks.empty())
    {
        out.ok = false;
        out.errorCode = "empty_content";
        out.errorMessage = AGENT_TXT(L"没有可导出的内容；请提供 blocks 或 text。",
                                     L"There is no content to export; provide blocks or text.");
        return false;
    }

    if (bOutIsDir)
        csOutput += L"\\document." + ExtForFormat(csFormat);

    CString csBaseOutput;
    NormalizeOutput(csOutput, csFormat, false, csBaseOutput, out);

    CString csParentErr;
    if (!EnsureParent(csBaseOutput, csParentErr))
    {
        out.ok = false;
        out.errorCode = "output_dir_missing";
        out.errorMessage = csParentErr;
        return false;
    }

    const CString csFinal = UniqueOutputPath(csBaseOutput);

    if (csFormat == L"pdf")
    {
        if (!_BuildPdf(args, blocks, csFinal, out))
            return false;
        out.summary.Format(AGENT_TXT(L"已导出文档 PDF，共 %d 页。", L"Document PDF exported, %d pages."),
                           JsInt(out.data, "pages", 0));
        out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
        out.data["format"] = "pdf";
        return true;
    }

    std::string text;
    std::vector<unsigned char> bytes;
    bool bDefaultBom = false;

    if (csFormat == L"txt")
    {
        text = _BuildTxt(blocks);
        bDefaultBom = false;
    }
    else if (csFormat == L"md")
    {
        text = _BuildMd(blocks);
        bDefaultBom = false;
    }
    else if (csFormat == L"html")
    {
        text = _BuildHtml(args, blocks, out);
        bDefaultBom = false;
    }
    else if (csFormat == L"rtf")
    {
        text = _BuildRtf(args, blocks);
    }
    else 
    {
        std::vector<std::pair<std::string, std::string> > links;
        text = _DocxBuild(args, blocks, out, links);
    }

    if (text.empty())
    {
        out.ok = false;
        out.errorCode = "internal";
        out.errorMessage = AGENT_TXT(L"文档内容为空。", L"The document content is empty.");
        return false;
    }

    if (csFormat == L"docx")
    {
        bytes.assign(text.begin(), text.end());
    }
    else if (csFormat == L"rtf")
    {
        bytes.assign(text.begin(), text.end());
    }
    else
    {
        bytes = EncodeText(text, JsStr(args, "encoding"), bDefaultBom);
    }

    CString csWriteErr;
    if (!WriteBytes(csFinal, bytes, csWriteErr))
    {
        out.ok = false;
        out.errorCode = "write_failed";
        out.errorMessage = csWriteErr;
        return false;
    }

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinal);
    out.data["format"] = (LPCSTR)_UnicodeToUtf8(csFormat);
    out.data["blocks"] = (int)blocks.size();
    out.data["bytes"] = (double)bytes.size();
    CString csUpper = csFormat;
    csUpper.MakeUpper();
    out.summary.Format(AGENT_TXT(L"已导出文档（%s）。", L"Document exported (%s)."),
                       (LPCWSTR)csUpper);
    return true;
}

} 

namespace
{
class CExportDocumentTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "export_document"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (AgentExportUtil::JsStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"export_document 需要 outputPath。", L"export_document requires outputPath.");
            return false;
        }
        if (!args.isObject())
        {
            err = AGENT_TXT(L"参数必须是对象。", L"Arguments must be an object.");
            return false;
        }
        const bool bHasBlocks = args.isMember("blocks") &&
            (args["blocks"].isArray() && args["blocks"].size() > 0);
        const bool bHasText = args.isMember("text") && args["text"].isString() &&
            !args["text"].asString().empty();
        const bool bHasTitle = args.isMember("title") && args["title"].isString() &&
            !args["title"].asString().empty();
        if (!bHasBlocks && !bHasText && !bHasTitle)
        {
            err = AGENT_TXT(L"export_document 需要 blocks、text 或 title。",
                            L"export_document requires blocks, text, or title.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        return AgentExportDoc::Export(args, out);
    }
};
}

IAgentTool* CreateExportDocumentTool()
{
    return new CExportDocumentTool();
}
