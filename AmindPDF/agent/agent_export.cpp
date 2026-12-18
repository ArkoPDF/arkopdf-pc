#include "pch.h"
#include "agent_export.h"
#include "agent_text.h"
#include "agent_pdf_util.h"
#include "agent_export_util.h"
#include "agent_zip.h"

#include "providersdk/include/arkopdf/Text.h"

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <map>
#include <string>
#include <vector>











namespace
{

const int kMaxColumns = 512;





CString _JsStr(const Json::Value& js, LPCSTR pszKey, LPCWSTR pszDef = L"")
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
        return CString(pszDef != NULL ? pszDef : L"");
    return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}

bool _JsBool(const Json::Value& js, LPCSTR pszKey, bool bDef)
{
    if (!js.isObject() || !js.isMember(pszKey))
        return bDef;
    const Json::Value& v = js[pszKey];
    if (v.isBool())
        return v.asBool();
    if (v.isNumeric())
        return v.asInt() != 0;
    return bDef;
}

double _JsDouble(const Json::Value& js, LPCSTR pszKey, double dDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isNumeric())
        return dDef;
    return js[pszKey].asDouble();
}

void _Fail(AgentToolResult& out, LPCSTR pszCode, LPCTSTR pszMsg)
{
    out.ok = false;
    out.errorCode = CString(pszCode);
    out.errorMessage = CString(pszMsg != NULL ? pszMsg : L"");
}

void _Warn(AgentToolResult& out, LPCTSTR pszMsg)
{
    out.warnings.push_back(CString(pszMsg != NULL ? pszMsg : L""));
}

CString _TrimNewline(CString cs)
{
    while (!cs.IsEmpty())
    {
        const wchar_t ch = cs[cs.GetLength() - 1];
        if (ch == L'\r' || ch == L'\n' || ch == L' ' || ch == L'\t')
            cs = cs.Left(cs.GetLength() - 1);
        else
            break;
    }
    return cs;
}

CString _JsonText(const Json::Value& v)
{
    if (v.isString())
        return _Utf8ToUnicode(CStringA(v.asCString()));
    if (v.isBool())
        return v.asBool() ? CString(L"true") : CString(L"false");
    if (v.isInt())
    {
        CString cs;
        cs.Format(L"%d", v.asInt());
        return cs;
    }
    if (v.isUInt())
    {
        CString cs;
        cs.Format(L"%u", v.asUInt());
        return cs;
    }
    if (v.isInt64())
    {
        CString cs;
        cs.Format(L"%I64d", (long long)v.asInt64());
        return cs;
    }
    if (v.isUInt64())
    {
        CString cs;
        cs.Format(L"%I64u", (unsigned long long)v.asUInt64());
        return cs;
    }
    if (v.isDouble())
    {
        CString cs;
        cs.Format(L"%.15g", v.asDouble());
        return cs;
    }
    if (v.isObject() || v.isArray())
    {
        Json::FastWriter writer;
        return _TrimNewline(_Utf8ToUnicode(CStringA(writer.write(v).c_str())));
    }
    return CString();
}

std::string _U8(const CString& cs)
{
    CStringA a = _UnicodeToUtf8(cs);
    return std::string(a.GetString(), (size_t)a.GetLength());
}

std::string _NumToU8(double d)
{
    CString cs;
    cs.Format(L"%.15g", d);
    return _U8(cs);
}





bool _IsDigit(wchar_t ch)
{
    return ch >= L'0' && ch <= L'9';
}

bool _LooksDate(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    if (cs.GetLength() < 8)
        return false;

    wchar_t sep = 0;
    int nSep = 0;
    int nPart = 0;
    CString parts[3];

    for (int i = 0; i < cs.GetLength(); ++i)
    {
        const wchar_t ch = cs[i];
        if (ch == L'-' || ch == L'/' || ch == L'.')
        {
            if (nSep > 0 && ch != sep)
                return false;
            sep = ch;
            ++nSep;
            if (nSep > 2)
                return false;
            nPart = nSep;
        }
        else if (_IsDigit(ch))
        {
            parts[nPart] += ch;
        }
        else
        {
            return false;
        }
    }

    if (nSep != 2)
        return false;

    for (int i = 0; i < 3; ++i)
    {
        if (parts[i].IsEmpty() || parts[i].GetLength() > 4)
            return false;
    }

    const bool bYearFirst = (parts[0].GetLength() == 4);
    const bool bYearLast  = (parts[2].GetLength() == 4);
    if (!bYearFirst && !bYearLast)
        return false;

    const int nMonth = _wtoi((LPCWSTR)parts[bYearFirst ? 1 : 0]);
    const int nDay   = _wtoi((LPCWSTR)parts[bYearFirst ? 2 : 1]);
    return nMonth >= 1 && nMonth <= 12 && nDay >= 1 && nDay <= 31;
}

bool _CommaGroupOk(const CString& csIntPart)
{
    int nStart = 0;
    int nGroup = 0;
    while (true)
    {
        const int nComma = csIntPart.Find(L',', nStart);
        const CString csGroup = (nComma < 0)
            ? csIntPart.Mid(nStart) : csIntPart.Mid(nStart, nComma - nStart);
        if (csGroup.IsEmpty() || csGroup.GetLength() > 3)
            return false;
        if (nGroup == 0)
        {
            if (csGroup.GetLength() > 3)
                return false;
        }
        else if (csGroup.GetLength() != 3)
        {
            return false;
        }
        ++nGroup;
        if (nComma < 0)
            break;
        nStart = nComma + 1;
    }
    return nGroup > 0;
}





bool _TryParseNumber(const CString& csIn, double& dOut, bool* pbCurrency = NULL)
{
    if (pbCurrency != NULL)
        *pbCurrency = false;

    CString cs = csIn;
    cs.Trim();
    if (cs.IsEmpty())
        return false;

    const wchar_t* pszCurrency = L"¥￥$€£";
    int nPos = 0;
    bool bCurrency = false;
    while (nPos < cs.GetLength() && wcschr(pszCurrency, cs[nPos]) != NULL)
    {
        ++nPos;
        bCurrency = true;
    }

    CString csNum = cs.Mid(nPos);
    csNum.Replace(L" ", L"");
    csNum.Replace(L" ", L"");
    while (!csNum.IsEmpty() &&
           wcschr(pszCurrency, csNum[csNum.GetLength() - 1]) != NULL)
    {
        csNum = csNum.Left(csNum.GetLength() - 1);
        bCurrency = true;
    }

    if (csNum.IsEmpty())
        return false;

    int nSign = 1;
    if (csNum[0] == L'+' || csNum[0] == L'-')
    {
        if (csNum[0] == L'-')
            nSign = -1;
        csNum = csNum.Mid(1);
    }
    
    int nCur2 = 0;
    while (nCur2 < csNum.GetLength() && wcschr(pszCurrency, csNum[nCur2]) != NULL)
    {
        ++nCur2;
        bCurrency = true;
    }
    if (nCur2 > 0)
        csNum = csNum.Mid(nCur2);
    while (!csNum.IsEmpty() &&
           wcschr(pszCurrency, csNum[csNum.GetLength() - 1]) != NULL)
    {
        csNum = csNum.Left(csNum.GetLength() - 1);
        bCurrency = true;
    }
    if (csNum.IsEmpty())
        return false;

    
    int nDots = 0;
    int nExp = 0;
    for (int i = 0; i < csNum.GetLength(); ++i)
    {
        const wchar_t ch = csNum[i];
        if (_IsDigit(ch))
            continue;
        if (ch == L'.')
        {
            ++nDots;
            if (nDots > 1)
                return false;
            continue;
        }
        if (ch == L',')
            continue;
        if (ch == L'e' || ch == L'E')
        {
            ++nExp;
            if (nExp > 1)
                return false;
            if (i + 1 < csNum.GetLength() &&
                (csNum[i + 1] == L'+' || csNum[i + 1] == L'-'))
                ++i;
            continue;
        }
        return false;
    }

    int nDot = csNum.Find(L'.');
    int nExpPos = csNum.FindOneOf(L"eE");
    int nIntEnd = csNum.GetLength();
    if (nDot >= 0 && nDot < nIntEnd) nIntEnd = nDot;
    if (nExpPos >= 0 && nExpPos < nIntEnd) nIntEnd = nExpPos;

    CString csIntPart = csNum.Left(nIntEnd);
    if (!csIntPart.IsEmpty() && csIntPart.Find(L',') >= 0)
    {
        if (!_CommaGroupOk(csIntPart))
            return false;
    }

    CString csPlain;
    for (int i = 0; i < csNum.GetLength(); ++i)
    {
        if (csNum[i] != L',')
            csPlain += csNum[i];
    }

    
    int nCut = csPlain.GetLength();
    const int nDot2 = csPlain.Find(L'.');
    const int nExp2 = csPlain.FindOneOf(L"eE");
    if (nDot2 >= 0 && nDot2 < nCut) nCut = nDot2;
    if (nExp2 >= 0 && nExp2 < nCut) nCut = nExp2;
    const CString csIntPlain = csPlain.Left(nCut);
    if (csIntPlain.GetLength() > 1 && csIntPlain[0] == L'0' &&
        _IsDigit(csIntPlain[1]))
        return false; 

    errno = 0;
    const wchar_t* pszBegin = (LPCWSTR)csPlain;
    wchar_t* pszEnd = NULL;
    const double d = wcstod(pszBegin, &pszEnd);
    if (pszEnd == pszBegin || pszEnd == NULL || *pszEnd != L'\0')
        return false;
    if (errno == ERANGE || !std::isfinite(d))
        return false;

    dOut = d * (double)nSign;
    if (pbCurrency != NULL)
        *pbCurrency = bCurrency;
    return true;
}

CString _NormType(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    cs.MakeLower();
    if (cs == L"text" || cs == L"string")
        return CString(L"text");
    if (cs == L"number" || cs == L"numeric" || cs == L"int" ||
        cs == L"integer" || cs == L"float" || cs == L"double")
        return CString(L"number");
    if (cs == L"date" || cs == L"datetime")
        return CString(L"date");
    if (cs == L"currency" || cs == L"money" || cs == L"amount")
        return CString(L"currency");
    return CString();
}

CString _InferColumnType(const std::vector<CString>& arrValues)
{
    bool bAny = false;
    bool bAllDate = true;
    bool bAllNumber = true;
    bool bAnyCurrency = false;

    for (size_t i = 0; i < arrValues.size(); ++i)
    {
        const CString& cs = arrValues[i];
        if (cs.IsEmpty())
            continue;
        bAny = true;

        if (!_LooksDate(cs))
            bAllDate = false;

        bool bCurrency = false;
        double d = 0.0;
        if (!_TryParseNumber(cs, d, &bCurrency))
            bAllNumber = false;
        else if (bCurrency)
            bAnyCurrency = true;
    }

    if (!bAny)
        return CString(L"text");
    if (bAllDate)
        return CString(L"date");
    if (bAllNumber)
        return bAnyCurrency ? CString(L"currency") : CString(L"number");
    return CString(L"text");
}

CString _ColumnLabel(const CString& csKey)
{
    CString csOut;
    bool bCapNext = true;
    for (int i = 0; i < csKey.GetLength(); ++i)
    {
        wchar_t ch = csKey[i];
        if (ch == L'_' || ch == L'-')
        {
            if (!csOut.IsEmpty() && csOut[csOut.GetLength() - 1] != L' ')
                csOut += L' ';
            bCapNext = true;
            continue;
        }
        if (bCapNext)
        {
            ch = (wchar_t)towupper(ch);
            bCapNext = false;
        }
        else if (i > 0 && iswupper(ch) &&
                 (iswlower(csKey[i - 1]) || iswdigit(csKey[i - 1])))
        {
            csOut += L' ';
        }
        csOut += ch;
    }
    return csOut;
}





struct ExportColumn
{
    CString key;
    CString label;
    CString type;   
    CString format; 
    double  width;  

    ExportColumn() : width(0.0) {}
};

struct ExportCell
{
    CString text;
    const Json::Value* raw;
    bool    numeric;
    double  number;

    ExportCell() : raw(NULL), numeric(false), number(0.0) {}
};

struct ExportOptions
{
    CString format;
    CString encoding;
    CString delimiter;
    CString sheetName;
    CString title;
    bool    header;
    bool    freezeHeader;
    bool    autoFilter;

    ExportOptions() : header(true), freezeHeader(true), autoFilter(false) {}
};

bool _IsScalar(const Json::Value& v)
{
    return v.isString() || v.isBool() || v.isNumeric();
}

void _DeriveColumns(const std::vector<const Json::Value*>& items,
                    std::vector<ExportColumn>& cols, CString& csError)
{
    cols.clear();
    std::vector<CString> keys;

    for (size_t i = 0; i < items.size() && (int)keys.size() < kMaxColumns; ++i)
    {
        const Json::Value& item = *items[i];
        if (!item.isObject())
            continue;

        for (auto it = item.begin(); it != item.end(); ++it)
        {
            if (!_IsScalar(*it))
                continue;

            const CString csKey = _Utf8ToUnicode(CStringA(it.key().asCString()));
            if (csKey.IsEmpty())
                continue;

            bool bSeen = false;
            for (size_t k = 0; k < keys.size(); ++k)
            {
                if (keys[k] == csKey)
                {
                    bSeen = true;
                    break;
                }
            }
            if (!bSeen)
                keys.push_back(csKey);
        }
    }

    for (size_t k = 0; k < keys.size(); ++k)
    {
        ExportColumn col;
        col.key = keys[k];
        col.label = _ColumnLabel(keys[k]);
        cols.push_back(col);
    }

    if (cols.empty())
        csError = AGENT_TXT(L"没有可导出的字段；请让计划提供 columns 或对象形式的 items。",
                            L"No exportable fields; the plan must provide columns or object items.");
}

bool _ResolveColumns(const Json::Value& args,
                     const std::vector<const Json::Value*>& items,
                     std::vector<ExportColumn>& cols, CString& csError)
{
    cols.clear();
    csError.Empty();

    const Json::Value& jsCols = args["columns"];
    if (jsCols.isArray() && jsCols.size() > 0)
    {
        for (Json::ArrayIndex i = 0; i < jsCols.size() && (int)cols.size() < kMaxColumns; ++i)
        {
            ExportColumn col;
            if (jsCols[i].isString())
            {
                col.key = _Utf8ToUnicode(CStringA(jsCols[i].asCString()));
                col.label = col.key;
            }
            else if (jsCols[i].isObject())
            {
                col.key = _JsStr(jsCols[i], "key");
                col.label = _JsStr(jsCols[i], "label");
                col.type = _NormType(_JsStr(jsCols[i], "type"));
                col.format = _JsStr(jsCols[i], "format");
                col.width = _JsDouble(jsCols[i], "width", 0.0);
            }
            else
            {
                continue;
            }

            if (col.key.IsEmpty())
                continue;
            if (col.label.IsEmpty())
                col.label = _ColumnLabel(col.key);
            if (col.width < 0.0)
                col.width = 0.0;
            cols.push_back(col);
        }
    }

    if (cols.empty())
        _DeriveColumns(items, cols, csError);

    return !cols.empty();
}





CString _UniqueOutputPath(const CString& csPath)
{
    if (GetFileAttributes(csPath) == INVALID_FILE_ATTRIBUTES)
        return csPath;

    const CString csExt = AgentPdfUtil::FileExt(csPath);
    const CString csStem = csExt.IsEmpty()
        ? csPath : csPath.Left(csPath.GetLength() - csExt.GetLength());

    for (int n = 1; n < 1000; ++n)
    {
        CString csCandidate;
        csCandidate.Format(L"%s_%d%s", (LPCWSTR)csStem, n, (LPCWSTR)csExt);
        if (GetFileAttributes(csCandidate) == INVALID_FILE_ATTRIBUTES)
            return csCandidate;
    }
    return csPath;
}

CString _NormFormat(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    cs.MakeLower();
    if (cs == L"htm")      cs = L"html";
    if (cs == L"markdown") cs = L"md";
    return cs;
}

bool _IsSupportedFormat(const CString& csFormat)
{
    return csFormat == L"xlsx" || csFormat == L"csv" || csFormat == L"tsv" ||
           csFormat == L"json" || csFormat == L"md"   || csFormat == L"html" ||
           csFormat == L"xml";
}

CString _FormatFromExt(const CString& csExtIn)
{
    CString cs = csExtIn;
    cs.MakeLower();
    if (cs == L".xlsx")     return CString(L"xlsx");
    if (cs == L".csv")      return CString(L"csv");
    if (cs == L".tsv")      return CString(L"tsv");
    if (cs == L".json")     return CString(L"json");
    if (cs == L".md" || cs == L".markdown") return CString(L"md");
    if (cs == L".html" || cs == L".htm")    return CString(L"html");
    if (cs == L".xml")      return CString(L"xml");
    return CString();
}

CString _ExtForFormat(const CString& csFormat)
{
    if (csFormat == L"xlsx") return CString(L"xlsx");
    if (csFormat == L"csv")  return CString(L"csv");
    if (csFormat == L"tsv")  return CString(L"tsv");
    if (csFormat == L"json") return CString(L"json");
    if (csFormat == L"md")   return CString(L"md");
    if (csFormat == L"html") return CString(L"html");
    if (csFormat == L"xml")  return CString(L"xml");
    return CString();
}

bool _ExtMatchesFormat(const CString& csExtIn, const CString& csFormat)
{
    CString cs = csExtIn;
    cs.MakeLower();
    if (csFormat == L"xlsx") return cs == L".xlsx";
    if (csFormat == L"csv")  return cs == L".csv";
    if (csFormat == L"tsv")  return cs == L".tsv";
    if (csFormat == L"json") return cs == L".json";
    if (csFormat == L"md")   return cs == L".md" || cs == L".markdown";
    if (csFormat == L"html") return cs == L".html" || cs == L".htm";
    if (csFormat == L"xml")  return cs == L".xml";
    return false;
}


bool _IsSelfItem(const Json::Value& item, const CString& csBaseOutput)
{
    if (!item.isObject())
        return false;

    const CString csBaseExt = AgentPdfUtil::FileExt(csBaseOutput);
    const CString csBaseStem = csBaseExt.IsEmpty()
        ? csBaseOutput : csBaseOutput.Left(csBaseOutput.GetLength() - csBaseExt.GetLength());
    CString csPrefix = csBaseStem + L"_";

    const LPCSTR s_keys[] = { "path", "newPath" };
    for (size_t i = 0; i < sizeof(s_keys) / sizeof(s_keys[0]); ++i)
    {
        if (!item.isMember(s_keys[i]) || !item[s_keys[i]].isString())
            continue;

        const CString csPath = _Utf8ToUnicode(CStringA(item[s_keys[i]].asCString()));
        if (csPath.IsEmpty())
            continue;
        if (csPath.CompareNoCase(csBaseOutput) == 0)
            return true;

        const CString csExt = AgentPdfUtil::FileExt(csPath);
        if (csExt.IsEmpty() || csExt.CompareNoCase(csBaseExt) != 0)
            continue;

        const CString csStem = csPath.Left(csPath.GetLength() - csExt.GetLength());
        if (csStem.CompareNoCase(csBaseStem) == 0)
            return true;

        if (csStem.GetLength() > csPrefix.GetLength() &&
            csStem.Left(csPrefix.GetLength()).CompareNoCase(csPrefix) == 0)
        {
            const CString csSuffix = csStem.Mid(csPrefix.GetLength());
            bool bDigits = !csSuffix.IsEmpty();
            for (int k = 0; k < csSuffix.GetLength(); ++k)
            {
                if (!iswdigit(csSuffix[k]))
                {
                    bDigits = false;
                    break;
                }
            }
            if (bDigits)
                return true;
        }
    }
    return false;
}





bool _NeedsFormulaGuard(const std::string& v, bool bNumeric)
{
    if (v.empty())
        return false;
    const char c = v[0];
    if (c == '=' || c == '@' || c == '\t' || c == '\r')
        return true;
    if (c == '+' || c == '-')
        return !bNumeric;
    return false;
}

std::string _CsvField(const std::string& s, const std::string& delim, bool bGuard)
{
    std::string v = s;
    if (bGuard && _NeedsFormulaGuard(v, false))
        v = "'" + v;

    const char cDelim = delim.empty() ? ',' : delim[0];
    bool bQuote = false;
    if (v.find(cDelim) != std::string::npos ||
        v.find('"') != std::string::npos ||
        v.find('\n') != std::string::npos ||
        v.find('\r') != std::string::npos)
        bQuote = true;

    if (!bQuote)
        return v;

    std::string out = "\"";
    for (size_t i = 0; i < v.size(); ++i)
    {
        if (v[i] == '"')
            out += "\"\"";
        else
            out += v[i];
    }
    out += "\"";
    return out;
}

std::string _BuildDelimited(const std::vector<ExportColumn>& cols,
                            const std::vector<std::vector<ExportCell> >& rows,
                            const std::string& delim, bool bHeader)
{
    std::string out;

    if (bHeader)
    {
        for (size_t c = 0; c < cols.size(); ++c)
        {
            if (c > 0) out += delim;
            out += _CsvField(_U8(cols[c].label), delim, true);
        }
        out += "\r\n";
    }

    for (size_t r = 0; r < rows.size(); ++r)
    {
        for (size_t c = 0; c < cols.size(); ++c)
        {
            if (c > 0) out += delim;
            const ExportCell& cell = rows[r][c];
            out += _CsvField(_U8(cell.text), delim, !cell.numeric);
        }
        out += "\r\n";
    }
    return out;
}





std::string _MdCell(const CString& csIn)
{
    std::string s = _U8(csIn);
    std::string out;
    for (size_t i = 0; i < s.size(); ++i)
    {
        const char c = s[i];
        if (c == '\\')
            out += "\\\\";
        else if (c == '|')
            out += "\\|";
        else if (c == '\r')
        {
            if (i + 1 < s.size() && s[i + 1] == '\n')
                ++i;
            out += "<br>";
        }
        else if (c == '\n')
            out += "<br>";
        else
            out += c;
    }
    return out;
}

std::string _BuildMarkdown(const ExportOptions& opt,
                           const std::vector<ExportColumn>& cols,
                           const std::vector<std::vector<ExportCell> >& rows)
{
    std::string out;
    if (!opt.title.IsEmpty())
        out += "# " + _U8(opt.title) + "\n\n";

    
    out += "|";
    for (size_t c = 0; c < cols.size(); ++c)
    {
        out += " ";
        if (opt.header)
            out += _MdCell(cols[c].label);
        out += " |";
    }
    out += "\n|";
    for (size_t c = 0; c < cols.size(); ++c)
        out += " --- |";
    out += "\n";

    for (size_t r = 0; r < rows.size(); ++r)
    {
        out += "|";
        for (size_t c = 0; c < cols.size(); ++c)
        {
            out += " ";
            out += _MdCell(rows[r][c].text);
            out += " |";
        }
        out += "\n";
    }
    return out;
}

std::string _XmlEscapeU8(const std::string& s, bool bAttr)
{
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i)
    {
        const unsigned char c = (unsigned char)s[i];
        if (c < 0x20 && c != '\t' && c != '\n' && c != '\r')
            continue; 
        switch (c)
        {
        case '&':  out += "&amp;"; break;
        case '<':  out += "&lt;"; break;
        case '>':  out += "&gt;"; break;
        case '"':  out += bAttr ? "&quot;" : "\""; break;
        case '\'': out += bAttr ? "&apos;" : "'"; break;
        default:   out += (char)c; break;
        }
    }
    return out;
}

std::string _HtmlCell(const CString& csIn)
{
    
    const std::string s = _U8(csIn);
    std::string out;
    std::string segment;
    for (size_t i = 0; i < s.size(); ++i)
    {
        const char c = s[i];
        if (c == '\r' || c == '\n')
        {
            if (c == '\r' && i + 1 < s.size() && s[i + 1] == '\n')
                ++i;
            out += _XmlEscapeU8(segment, false);
            out += "<br>";
            segment.clear();
        }
        else
        {
            segment += c;
        }
    }
    out += _XmlEscapeU8(segment, false);
    return out;
}

std::string _BuildHtml(const ExportOptions& opt, const CString& csEncLabel,
                       const std::vector<ExportColumn>& cols,
                       const std::vector<std::vector<ExportCell> >& rows)
{
    std::string out;
    out += "<!DOCTYPE html>\n<html>\n<head>\n<meta charset=\"";
    out += _U8(csEncLabel);
    out += "\">\n<title>";
    out += _XmlEscapeU8(_U8(opt.title.IsEmpty() ? CString(L"Export") : opt.title), false);
    out += "</title>\n<style>\n"
           "body{font-family:-apple-system,'Segoe UI',Arial,sans-serif;margin:24px;color:#222;}\n"
           "table{border-collapse:collapse;width:100%;font-size:14px;}\n"
           "th,td{border:1px solid #d0d0d0;padding:6px 10px;text-align:left;vertical-align:top;}\n"
           "th{background:#f5f5f5;font-weight:600;}\n"
           "</style>\n</head>\n<body>\n";

    if (!opt.title.IsEmpty())
    {
        out += "<h1>";
        out += _XmlEscapeU8(_U8(opt.title), false);
        out += "</h1>\n";
    }

    out += "<table>\n";
    if (opt.header)
    {
        out += "<thead><tr>";
        for (size_t c = 0; c < cols.size(); ++c)
        {
            out += "<th>";
            out += _XmlEscapeU8(_U8(cols[c].label), false);
            out += "</th>";
        }
        out += "</tr></thead>\n";
    }

    out += "<tbody>\n";
    for (size_t r = 0; r < rows.size(); ++r)
    {
        out += "<tr>";
        for (size_t c = 0; c < cols.size(); ++c)
        {
            out += "<td>";
            out += _HtmlCell(rows[r][c].text);
            out += "</td>";
        }
        out += "</tr>\n";
    }
    out += "</tbody>\n</table>\n</body>\n</html>\n";
    return out;
}

std::string _BuildXml(const CString& csEncLabel,
                      const std::vector<ExportColumn>& cols,
                      const std::vector<std::vector<ExportCell> >& rows)
{
    std::string out;
    out += "<?xml version=\"1.0\" encoding=\"";
    out += _U8(csEncLabel);
    out += "\"?>\n<rows>\n";

    for (size_t r = 0; r < rows.size(); ++r)
    {
        out += "  <row>\n";
        for (size_t c = 0; c < cols.size(); ++c)
        {
            out += "    <field name=\"";
            out += _XmlEscapeU8(_U8(cols[c].key), true);
            out += "\">";
            out += _XmlEscapeU8(_U8(rows[r][c].text), false);
            out += "</field>\n";
        }
        out += "  </row>\n";
    }

    out += "</rows>\n";
    return out;
}

std::string _JsonIndent(int nLevel)
{
    return std::string((size_t)nLevel * 2, ' ');
}

std::string _JsonEscape(const std::string& s)
{
    std::string out = "\"";
    for (size_t i = 0; i < s.size(); ++i)
    {
        const unsigned char c = (unsigned char)s[i];
        switch (c)
        {
        case '"':  out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\b': out += "\\b";  break;
        case '\f': out += "\\f";  break;
        case '\n': out += "\\n";  break;
        case '\r': out += "\\r";  break;
        case '\t': out += "\\t";  break;
        default:
            if (c < 0x20)
            {
                char szBuf[8];
                sprintf_s(szBuf, sizeof(szBuf), "\\u%04x", (unsigned int)c);
                out += szBuf;
            }
            else
            {
                out += (char)c; 
            }
            break;
        }
    }
    out += "\"";
    return out;
}

void _JsonValueTo(const Json::Value& v, std::string& out, int nLevel);

void _JsonArrayTo(const Json::Value& v, std::string& out, int nLevel)
{
    if (v.size() == 0)
    {
        out += "[]";
        return;
    }
    out += "[\n";
    for (Json::ArrayIndex i = 0; i < v.size(); ++i)
    {
        out += _JsonIndent(nLevel + 1);
        _JsonValueTo(v[i], out, nLevel + 1);
        out += (i + 1 < v.size()) ? ",\n" : "\n";
    }
    out += _JsonIndent(nLevel) + "]";
}

void _JsonObjectTo(const Json::Value& v, std::string& out, int nLevel)
{
    if (v.size() == 0)
    {
        out += "{}";
        return;
    }
    out += "{\n";
    Json::Value::const_iterator it = v.begin();
    for (; it != v.end(); ++it)
    {
        out += _JsonIndent(nLevel + 1);
        out += _JsonEscape(it.name());
        out += ": ";
        _JsonValueTo(*it, out, nLevel + 1);

        Json::Value::const_iterator itNext = it;
        ++itNext;
        out += (itNext != v.end()) ? ",\n" : "\n";
    }
    out += _JsonIndent(nLevel) + "}";
}

void _JsonValueTo(const Json::Value& v, std::string& out, int nLevel)
{
    if (v.isNull())
        out += "null";
    else if (v.isBool())
        out += v.asBool() ? "true" : "false";
    else if (v.isString())
        out += _JsonEscape(v.asCString());
    else if (v.isInt())
        out += std::to_string(v.asInt());
    else if (v.isUInt())
        out += std::to_string(v.asUInt());
    else if (v.isInt64())
        out += std::to_string((long long)v.asInt64());
    else if (v.isUInt64())
        out += std::to_string((unsigned long long)v.asUInt64());
    else if (v.isDouble())
        out += _NumToU8(v.asDouble());
    else if (v.isArray())
        _JsonArrayTo(v, out, nLevel);
    else if (v.isObject())
        _JsonObjectTo(v, out, nLevel);
    else
        out += "null";
}

std::string _BuildJson(const std::vector<ExportColumn>& cols,
                       const std::vector<std::vector<ExportCell> >& rows)
{
    
    std::string out = "[\n";
    for (size_t r = 0; r < rows.size(); ++r)
    {
        out += _JsonIndent(1) + "{\n";
        for (size_t c = 0; c < cols.size(); ++c)
        {
            out += _JsonIndent(2);
            out += _JsonEscape(_U8(cols[c].key));
            out += ": ";
            if (rows[r][c].raw != NULL)
                _JsonValueTo(*rows[r][c].raw, out, 2);
            else
                out += "null";
            out += (c + 1 < cols.size()) ? ",\n" : "\n";
        }
        out += _JsonIndent(1);
        out += (r + 1 < rows.size()) ? "},\n" : "}\n";
    }
    out += "]\n";
    return out;
}

std::string _CellRef(int nCol0, int nRow1)
{
    std::string s;
    int c = nCol0 + 1;
    while (c > 0)
    {
        const int rem = (c - 1) % 26;
        s.insert(s.begin(), (char)('A' + rem));
        c = (c - 1) / 26;
    }
    char szRow[32];
    sprintf_s(szRow, sizeof(szRow), "%d", nRow1);
    return s + szRow;
}

CString _SanitizeSheetName(const CString& csIn)
{
    CString out = csIn;
    out.Trim();
    for (int i = 0; i < out.GetLength(); ++i)
    {
        const wchar_t ch = out[i];
        if (ch == L'[' || ch == L']' || ch == L':' || ch == L'*' ||
            ch == L'?' || ch == L'/' || ch == L'\\')
            out.SetAt(i, L'_');
    }
    if (out.GetLength() > 31)
        out = out.Left(31);
    out.Trim();
    if (out.IsEmpty())
        out = L"Sheet1";
    if (out[0] == L'\'')
        out = L"_" + out;
    if (out.CompareNoCase(L"History") == 0)
        out = L"Sheet1";
    return out;
}

double _DisplayWidth(const CString& cs)
{
    double w = 0.0;
    for (int i = 0; i < cs.GetLength(); ++i)
    {
        const unsigned int ch = (unsigned int)cs[i];
        
        const bool bWide =
            (ch >= 0x1100 && ch <= 0x115F) ||
            (ch >= 0x2E80 && ch <= 0xA4CF) ||
            (ch >= 0xAC00 && ch <= 0xD7A3) ||
            (ch >= 0xF900 && ch <= 0xFAFF) ||
            (ch >= 0xFE30 && ch <= 0xFE4F) ||
            (ch >= 0xFF00 && ch <= 0xFF60) ||
            (ch >= 0xFFE0 && ch <= 0xFFE6);
        w += bWide ? 2.0 : 1.0;
    }
    return w;
}

struct XlsxFmt
{
    std::vector<CString> customCodes;
    std::map<std::string, int> codeToId;
    std::vector<int> xfFmtIds;
    std::map<int, int> xfByFmt;

    XlsxFmt()
    {
        
        xfFmtIds.push_back(0);
        xfFmtIds.push_back(0);
        xfByFmt[0] = 0;
    }

    int xfForFmt(int nFmtId)
    {
        std::map<int, int>::iterator it = xfByFmt.find(nFmtId);
        if (it != xfByFmt.end())
            return it->second;
        const int nXf = (int)xfFmtIds.size();
        xfFmtIds.push_back(nFmtId);
        xfByFmt[nFmtId] = nXf;
        return nXf;
    }

    int styleFor(const ExportColumn& col)
    {
        if (col.type != L"number" && col.type != L"currency")
            return 0;

        int nFmtId = 0;
        if (!col.format.IsEmpty())
        {
            const std::string code = _U8(col.format);
            std::map<std::string, int>::iterator it = codeToId.find(code);
            if (it == codeToId.end())
            {
                nFmtId = 164 + (int)customCodes.size();
                codeToId[code] = nFmtId;
                customCodes.push_back(col.format);
            }
            else
            {
                nFmtId = it->second;
            }
        }
        else if (col.type == L"currency")
        {
            nFmtId = 4; 
        }

        return xfForFmt(nFmtId);
    }
};

std::string _BuildStylesXml(XlsxFmt& fmt)
{
    std::string out;
    out += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    out += "<styleSheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">";

    if (!fmt.customCodes.empty())
    {
        out += "<numFmts count=\"" + std::to_string((int)fmt.customCodes.size()) + "\">";
        for (size_t i = 0; i < fmt.customCodes.size(); ++i)
        {
            const int id = 164 + (int)i;
            out += "<numFmt numFmtId=\"" + std::to_string(id) + "\" formatCode=\"";
            out += _XmlEscapeU8(_U8(fmt.customCodes[i]), true);
            out += "\"/>";
        }
        out += "</numFmts>";
    }

    out += "<fonts count=\"2\">"
           "<font><sz val=\"11\"/><color theme=\"1\"/><name val=\"Calibri\"/><family val=\"2\"/></font>"
           "<font><b/><sz val=\"11\"/><color theme=\"1\"/><name val=\"Calibri\"/><family val=\"2\"/></font>"
           "</fonts>";
    out += "<fills count=\"2\">"
           "<fill><patternFill patternType=\"none\"/></fill>"
           "<fill><patternFill patternType=\"gray125\"/></fill>"
           "</fills>";
    out += "<borders count=\"1\"><border><left/><right/><top/><bottom/><diagonal/></border></borders>";
    out += "<cellStyleXfs count=\"1\"><xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\"/></cellStyleXfs>";

    out += "<cellXfs count=\"" + std::to_string((int)fmt.xfFmtIds.size()) + "\">";
    for (size_t i = 0; i < fmt.xfFmtIds.size(); ++i)
    {
        if (i == 0)
        {
            out += "<xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\" xfId=\"0\"/>";
        }
        else if (i == 1)
        {
            out += "<xf numFmtId=\"0\" fontId=\"1\" fillId=\"0\" borderId=\"0\" xfId=\"0\" applyFont=\"1\"/>";
        }
        else
        {
            out += "<xf numFmtId=\"" + std::to_string(fmt.xfFmtIds[i]) +
                   "\" fontId=\"0\" fillId=\"0\" borderId=\"0\" xfId=\"0\" applyNumberFormat=\"1\"/>";
        }
    }
    out += "</cellXfs>";

    out += "<cellStyles count=\"1\"><cellStyle name=\"Normal\" xfId=\"0\" builtinId=\"0\"/></cellStyles>";
    out += "<dxfs count=\"0\"/>";
    out += "<tableStyles count=\"0\" defaultTableStyle=\"TableStyleMedium2\" defaultPivotStyle=\"PivotStyleLight16\"/>";
    out += "</styleSheet>\n";
    return out;
}

std::string _BuildSheetXml(const ExportOptions& opt,
                           const std::vector<ExportColumn>& cols,
                           const std::vector<std::vector<ExportCell> >& rows,
                           XlsxFmt& fmt)
{
    const int nCols = (int)cols.size();
    const int nDataRows = (int)rows.size();
    const int nFirstDataRow = opt.header ? 2 : 1;
    const int nTotalRows = nDataRows + (opt.header ? 1 : 0);

    std::vector<int> arrStyles((size_t)nCols, 0);
    for (int c = 0; c < nCols; ++c)
        arrStyles[c] = fmt.styleFor(cols[c]);

    std::string out;
    out += "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n";
    out += "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">";

    const int nLastRow = nTotalRows > 0 ? nTotalRows : 1;
    out += "<dimension ref=\"A1:" + _CellRef(nCols - 1, nLastRow) + "\"/>";

    out += "<sheetViews><sheetView workbookViewId=\"0\">";
    if (opt.header && opt.freezeHeader)
    {
        out += "<pane ySplit=\"1\" topLeftCell=\"A2\" activePane=\"bottomLeft\" state=\"frozen\"/>";
        out += "<selection pane=\"bottomLeft\" activeCell=\"A2\" sqref=\"A2\"/>";
    }
    out += "</sheetView></sheetViews>";

    out += "<sheetFormatPr defaultRowHeight=\"15\"/>";

    out += "<cols>";
    for (int c = 0; c < nCols; ++c)
    {
        double w = cols[c].width;
        if (w <= 0.0)
        {
            double maxw = _DisplayWidth(cols[c].label);
            for (int r = 0; r < nDataRows; ++r)
                maxw = (std::max)(maxw, _DisplayWidth(rows[r][c].text));
            w = maxw + 2.0;
            if (w < 8.0)  w = 8.0;
            if (w > 60.0) w = 60.0;
        }

        char szBuf[64];
        sprintf_s(szBuf, sizeof(szBuf), "%.2f", w);
        out += "<col min=\"" + std::to_string(c + 1) +
               "\" max=\"" + std::to_string(c + 1) +
               "\" width=\"" + szBuf + "\" customWidth=\"1\"/>";
    }
    out += "</cols>";

    out += "<sheetData>";
    if (opt.header)
    {
        out += "<row r=\"1\">";
        for (int c = 0; c < nCols; ++c)
        {
            out += "<c r=\"" + _CellRef(c, 1) + "\" t=\"inlineStr\" s=\"1\"><is><t xml:space=\"preserve\">";
            out += _XmlEscapeU8(_U8(cols[c].label), false);
            out += "</t></is></c>";
        }
        out += "</row>";
    }

    for (int r = 0; r < nDataRows; ++r)
    {
        const int nRow = nFirstDataRow + r;
        out += "<row r=\"" + std::to_string(nRow) + "\">";
        for (int c = 0; c < nCols; ++c)
        {
            const ExportCell& cell = rows[r][c];
            if (cell.text.IsEmpty())
                continue;

            const std::string ref = _CellRef(c, nRow);
            const int nStyle = arrStyles[c];

            if (cell.numeric && (cols[c].type == L"number" || cols[c].type == L"currency"))
            {
                out += "<c r=\"" + ref + "\"";
                if (nStyle > 0)
                    out += " s=\"" + std::to_string(nStyle) + "\"";
                out += "><v>" + _NumToU8(cell.number) + "</v></c>";
            }
            else
            {
                out += "<c r=\"" + ref + "\" t=\"inlineStr\"";
                if (nStyle > 0)
                    out += " s=\"" + std::to_string(nStyle) + "\"";
                out += "><is><t xml:space=\"preserve\">";
                out += _XmlEscapeU8(_U8(cell.text), false);
                out += "</t></is></c>";
            }
        }
        out += "</row>";
    }
    out += "</sheetData>";

    if (opt.autoFilter && nTotalRows > 0)
    {
        out += "<autoFilter ref=\"A1:" + _CellRef(nCols - 1, nTotalRows) + "\"/>";
    }

    out += "</worksheet>\n";
    return out;
}

std::vector<unsigned char> _BuildXlsx(const ExportOptions& opt,
                                      const std::vector<ExportColumn>& cols,
                                      const std::vector<std::vector<ExportCell> >& rows,
                                      AgentToolResult& out)
{
    XlsxFmt fmt;

    const CString csSheet = _SanitizeSheetName(
        !opt.sheetName.IsEmpty() ? opt.sheetName :
        (!opt.title.IsEmpty() ? opt.title : CString(L"Sheet1")));

    std::string contentTypes =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
        "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
        "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
        "<Override PartName=\"/xl/workbook.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/>"
        "<Override PartName=\"/xl/worksheets/sheet1.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/>"
        "<Override PartName=\"/xl/styles.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\"/>"
        "</Types>\n";

    std::string rootRels =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
        "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"xl/workbook.xml\"/>"
        "</Relationships>\n";

    std::string workbook =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" "
        "xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\">"
        "<sheets><sheet name=\"" + _XmlEscapeU8(_U8(csSheet), true) +
        "\" sheetId=\"1\" r:id=\"rId1\"/></sheets></workbook>\n";

    std::string workbookRels =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
        "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\" Target=\"worksheets/sheet1.xml\"/>"
        "<Relationship Id=\"rId2\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" Target=\"styles.xml\"/>"
        "</Relationships>\n";

    const std::string sheet = _BuildSheetXml(opt, cols, rows, fmt);
    const std::string styles = _BuildStylesXml(fmt);

    std::vector<AgentZip::Entry> entries;
    AgentZip::Entry e;

    e.name = "[Content_Types].xml"; e.data = contentTypes; entries.push_back(e);
    e.name = "_rels/.rels";         e.data = rootRels;     entries.push_back(e);
    e.name = "xl/workbook.xml";     e.data = workbook;     entries.push_back(e);
    e.name = "xl/_rels/workbook.xml.rels"; e.data = workbookRels; entries.push_back(e);
    e.name = "xl/worksheets/sheet1.xml";   e.data = sheet;        entries.push_back(e);
    e.name = "xl/styles.xml";       e.data = styles;       entries.push_back(e);

    (void)out;
    return AgentZip::BuildStored(entries);
}





CString _EncLabel(const CString& csEnc)
{
    CString e = csEnc;
    e.MakeLower();
    if (e.Left(6) == L"utf-16")
        return CString(L"utf-16");
    return CString(L"utf-8");
}

std::vector<unsigned char> _EncodeText(const std::string& utf8, const CString& csEncIn,
                                       bool bDefaultBom)
{
    CString enc = csEncIn;
    enc.Trim();
    enc.MakeLower();
    if (enc.IsEmpty())
        enc = bDefaultBom ? CString(L"utf-8-bom") : CString(L"utf-8");

    std::vector<unsigned char> out;

    if (enc == L"utf-16le" || enc == L"utf-16" || enc == L"utf16le")
    {
        out.push_back(0xFF);
        out.push_back(0xFE);
        const CString cs = _Utf8ToUnicode(CStringA(utf8.c_str()));
        for (int i = 0; i < cs.GetLength(); ++i)
        {
            const unsigned int ch = (unsigned int)cs[i];
            out.push_back((unsigned char)(ch & 0xFF));
            out.push_back((unsigned char)((ch >> 8) & 0xFF));
        }
        return out;
    }

    if (enc == L"utf-16be" || enc == L"utf16be")
    {
        out.push_back(0xFE);
        out.push_back(0xFF);
        const CString cs = _Utf8ToUnicode(CStringA(utf8.c_str()));
        for (int i = 0; i < cs.GetLength(); ++i)
        {
            const unsigned int ch = (unsigned int)cs[i];
            out.push_back((unsigned char)((ch >> 8) & 0xFF));
            out.push_back((unsigned char)(ch & 0xFF));
        }
        return out;
    }

    if (enc == L"utf-8-bom" || enc == L"utf8-bom" || enc == L"utf-8 bom")
    {
        out.push_back(0xEF);
        out.push_back(0xBB);
        out.push_back(0xBF);
    }

    out.insert(out.end(), utf8.begin(), utf8.end());
    return out;
}

bool _WriteBytes(const CString& csPath, const std::vector<unsigned char>& bytes,
                 CString& csError)
{
    HANDLE h = CreateFileW(csPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
    {
        csError = AGENT_TXT(L"无法创建输出文件：", L"Could not create the output file: ") + csPath;
        return false;
    }

    size_t nOff = 0;
    while (nOff < bytes.size())
    {
        size_t nRemain = bytes.size() - nOff;
        DWORD nChunk = (DWORD)(nRemain > (1u << 20) ? (1u << 20) : nRemain);
        DWORD nWritten = 0;
        if (!WriteFile(h, bytes.data() + nOff, nChunk, &nWritten, NULL) ||
            nWritten != nChunk)
        {
            CloseHandle(h);
            DeleteFileW(csPath);
            csError = AGENT_TXT(L"写入文件失败：", L"Failed to write the file: ") + csPath;
            return false;
        }
        nOff += nWritten;
    }

    CloseHandle(h);
    return true;
}





bool _ExportData(const Json::Value& args, AgentToolResult& out)
{
    CString csOutput = _JsStr(args, "outputPath");
    if (csOutput.IsEmpty())
    {
        _Fail(out, "invalid_args",
              AGENT_TXT(L"export_data 需要 outputPath。", L"export_data requires outputPath."));
        return false;
    }

    bool bOutIsDir = false;
    CString csOutWarn;
    csOutput = AgentExportUtil::NormalizeUserOutput(csOutput, bOutIsDir, csOutWarn);
    if (!csOutWarn.IsEmpty())
        _Warn(out, csOutWarn);

    if (!args.isMember("items") || !args["items"].isArray())
    {
        _Fail(out, "invalid_args",
              AGENT_TXT(L"export_data 需要 items 数组。", L"export_data requires an items array."));
        return false;
    }
    const Json::Value& items = args["items"];

    ExportOptions opt;
    opt.title = _JsStr(args, "title");
    const Json::Value& jsOpt = args["options"];
    if (jsOpt.isObject())
    {
        opt.sheetName    = _JsStr(jsOpt, "sheetName");
        opt.encoding     = _JsStr(jsOpt, "encoding");
        opt.delimiter    = _JsStr(jsOpt, "delimiter");
        opt.header       = _JsBool(jsOpt, "header", true);
        opt.freezeHeader = _JsBool(jsOpt, "freezeHeader", true);
        opt.autoFilter   = _JsBool(jsOpt, "autoFilter", false);
    }

    
    CString csFormat = _NormFormat(_JsStr(args, "format"));
    if (csFormat.IsEmpty() && !bOutIsDir)
        csFormat = _FormatFromExt(AgentPdfUtil::FileExt(csOutput));
    if (csFormat.IsEmpty())
    {
        _Fail(out, "unknown_format",
              AGENT_TXT(L"无法从后缀判断导出格式；请显式提供 format。",
                        L"Could not infer the export format from the extension; provide format explicitly."));
        return false;
    }
    if (!_IsSupportedFormat(csFormat))
    {
        _Fail(out, "unsupported_format",
              AGENT_TXT(L"暂不支持的导出格式。", L"Export format is not supported."));
        return false;
    }
    opt.format = csFormat;

    
    if (bOutIsDir)
        csOutput += L"\\export." + _ExtForFormat(csFormat);

    
    CString csBaseOutput = csOutput;
    const CString csExt = AgentPdfUtil::FileExt(csBaseOutput);
    if (csExt.IsEmpty())
    {
        csBaseOutput += L"." + _ExtForFormat(csFormat);
    }
    else if (!_ExtMatchesFormat(csExt, csFormat))
    {
        csBaseOutput = csBaseOutput.Left(csBaseOutput.GetLength() - csExt.GetLength()) +
                       L"." + _ExtForFormat(csFormat);
        _Warn(out, AGENT_TXT(L"输出后缀与 format 不一致，已按 format 改写。",
                             L"Output extension did not match the format; it was replaced."));
    }

    
    std::vector<const Json::Value*> arrItems;
    for (Json::ArrayIndex i = 0; i < items.size(); ++i)
    {
        if (_IsSelfItem(items[i], csBaseOutput))
            continue;
        arrItems.push_back(&items[i]);
    }

    if (arrItems.empty())
    {
        _Fail(out, "empty_items",
              AGENT_TXT(L"没有可导出的数据行。", L"There are no data rows to export."));
        return false;
    }

    std::vector<ExportColumn> cols;
    CString csColumnErr;
    if (!_ResolveColumns(args, arrItems, cols, csColumnErr))
    {
        _Fail(out, "no_columns", csColumnErr);
        return false;
    }

    
    std::vector<std::vector<ExportCell> > rows;
    rows.reserve(arrItems.size());
    for (size_t i = 0; i < arrItems.size(); ++i)
    {
        const Json::Value& item = *arrItems[i];
        std::vector<ExportCell> row;
        row.reserve(cols.size());
        for (size_t c = 0; c < cols.size(); ++c)
        {
            ExportCell cell;
            if (item.isObject() && item.isMember((LPCSTR)_UnicodeToUtf8(cols[c].key)))
            {
                const Json::Value& v = item[(LPCSTR)_UnicodeToUtf8(cols[c].key)];
                cell.raw = &v;
                cell.text = _JsonText(v);
            }
            row.push_back(cell);
        }
        rows.push_back(row);
    }

    for (size_t c = 0; c < cols.size(); ++c)
    {
        if (cols[c].type.IsEmpty())
        {
            std::vector<CString> vals;
            vals.reserve(rows.size());
            for (size_t r = 0; r < rows.size(); ++r)
                vals.push_back(rows[r][c].text);
            cols[c].type = _InferColumnType(vals);
        }
    }

    for (size_t r = 0; r < rows.size(); ++r)
    {
        for (size_t c = 0; c < cols.size(); ++c)
        {
            if (cols[c].type == L"number" || cols[c].type == L"currency")
                rows[r][c].numeric = _TryParseNumber(rows[r][c].text, rows[r][c].number);
        }
    }

    
    CString csParentErr;
    if (!AgentPdfUtil::EnsureParentDirExists(csBaseOutput, csParentErr))
    {
        _Fail(out, "output_dir_missing", csParentErr);
        return false;
    }
    const CString csFinalOutput = _UniqueOutputPath(csBaseOutput);

    
    std::vector<unsigned char> bytes;
    if (csFormat == L"xlsx")
    {
        bytes = _BuildXlsx(opt, cols, rows, out);
    }
    else
    {
        std::string text;
        const bool bDelimited = (csFormat == L"csv" || csFormat == L"tsv");
        const CString csEncLabel = _EncLabel(opt.encoding);

        if (csFormat == L"csv" || csFormat == L"tsv")
        {
            CString csDelim = opt.delimiter;
            if (csDelim.IsEmpty())
                csDelim = (csFormat == L"tsv") ? CString(L"\t") : CString(L",");
            else if (csDelim.CompareNoCase(L"tab") == 0)
                csDelim = L"\t";
            text = _BuildDelimited(cols, rows, _U8(csDelim), opt.header);
            if (text.empty() && !rows.empty())
            {
                _Fail(out, "internal",
                      AGENT_TXT(L"序列化结果为空。", L"Serialization produced an empty result."));
                return false;
            }
        }
        else if (csFormat == L"md")
        {
            text = _BuildMarkdown(opt, cols, rows);
        }
        else if (csFormat == L"html")
        {
            text = _BuildHtml(opt, csEncLabel, cols, rows);
        }
        else if (csFormat == L"xml")
        {
            text = _BuildXml(csEncLabel, cols, rows);
        }
        else 
        {
            text = _BuildJson(cols, rows);
        }

        bytes = _EncodeText(text, opt.encoding, bDelimited);
    }

    if (bytes.empty() && csFormat != L"xlsx")
    {
        _Fail(out, "internal",
              AGENT_TXT(L"导出内容为空。", L"The exported content is empty."));
        return false;
    }

    CString csWriteErr;
    if (!_WriteBytes(csFinalOutput, bytes, csWriteErr))
    {
        _Fail(out, "write_failed", csWriteErr);
        return false;
    }

    CString csFormatUpper = csFormat;
    csFormatUpper.MakeUpper();

    out.ok = true;
    out.data["path"] = (LPCSTR)_UnicodeToUtf8(csFinalOutput);
    out.data["format"] = (LPCSTR)_UnicodeToUtf8(csFormat);
    out.data["rows"] = (int)rows.size();
    out.data["columns"] = (int)cols.size();
    out.data["bytes"] = (double)bytes.size();
    out.summary.Format(
        AGENT_TXT(L"已导出 %d 行到 %s。", L"Exported %d rows to %s."),
        (int)rows.size(), (LPCWSTR)csFormatUpper);
    return true;
}

class CExportDataTool : public IAgentTool
{
public:
    LPCSTR Name() const override { return "export_data"; }
    int Ring() const override { return 2; }
    bool RunsOnUiThread() const override { return false; }
    bool NeedsConfirm() const override { return true; }
    bool Reversible() const override { return false; }

    bool Validate(const Json::Value& args, CString& err) const override
    {
        if (_JsStr(args, "outputPath").IsEmpty())
        {
            err = AGENT_TXT(L"export_data 需要 outputPath。", L"export_data requires outputPath.");
            return false;
        }
        if (!args.isObject() || !args.isMember("items") || !args["items"].isArray())
        {
            err = AGENT_TXT(L"export_data 需要 items 数组。", L"export_data requires an items array.");
            return false;
        }
        
        if (args.isMember("columns") && !args["columns"].isArray())
        {
            err = AGENT_TXT(L"columns 必须是数组。", L"columns must be an array.");
            return false;
        }
        return true;
    }

    bool Execute(const Json::Value& args, AgentToolResult& out) override
    {
        return _ExportData(args, out);
    }
};

} 

IAgentTool* CreateExportDataTool()
{
    return new CExportDataTool();
}
