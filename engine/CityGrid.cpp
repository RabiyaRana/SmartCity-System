#include "CityGrid.h"
#include <string>
#include <climits>

using namespace std;

bool higherPriority(Incident* a, Incident* b)
{
    PriorityComparator compare;
    return compare(a, b);
}

namespace {
    const int MAXID = 999999999;;

    bool isWs(char c)
    {
        return c == ' ' || c == '\t';
    }

    //removes leading and trailing whitespace from a string
    string trim(const string& s)
    {
        int a = 0, b = (int)s.size();

        while (a < b && isWs(s[a]))
            ++a;

        while (b > a && isWs(s[b - 1]))
            --b;

        return s.substr(a, b - a);
    }
    //removes carriage return from the end of a string if it exists
    void stripCR(string& s)
    {
        int len = (int)s.size();

        if (len > 0 && s[len - 1] == '\r')
            s.erase(len - 1);
    }

    bool parseInt(const string& s, int lo, int hi, int& out)
    {
        if (s.empty() || s.size() > 9)     
            return false;

        long long v = 0;
        int len = (int)s.size();

        for (int i = 0; i < len; ++i)
        {
            if (s[i] < '0' || s[i] > '9')
                return false;

            int digit = s[i] - '0';

            if (v > hi / 10 || (v == hi / 10 && digit > hi % 10))
                return false;

            v = v * 10 + digit;
        }

        if (v < lo || v > hi)
            return false;

        out = (int)v;
        return true;
    }

    bool validJType(const string& t)
    {
        return t == "HOSPITAL" || t == "FIRE" ||
            t == "POLICE" || t == "DEPOT" ||
            t == "PLAIN";
    }

    bool validCategory(const string& c)
    {
        return c == "MEDICAL" || c == "FIRE" || c == "CRIME";
    }

    int splitBar(const string& line, string* parts, int maxParts)
    {
        int n = 0;
        string cur;
        int len = (int)line.size();

        for (int i = 0; i <= len; ++i)
        {
            if (i == len || line[i] == '|')
            {
                if (n < maxParts)
                    parts[n] = cur;

                ++n;
                cur.clear();
            }
            else
                cur += line[i];
        }

        return n;
    }

    int tokenize(const string& line, string* tok, int maxTok)
    {
        int n = 0;
        int i = 0;
        int len = (int)line.size();

        while (i < len)
        {
            while (i < len && isWs(line[i]))
                ++i;

            if (i >= len)
                break;

            int j = i;

            while (j < len && !isWs(line[j]))
                ++j;

            if (n < maxTok)
                tok[n] = line.substr(i, j - i);

            ++n;
            i = j;
        }

        return n;
    }
	// returns the expected number of arguments for a command, or -1 if unknown

    int expectedArgs(const string& c)
    {
        if (c == "CITY_ADD") return 3;
        if (c == "INC_REPORT") return 5;

        if (c == "CITY_FIND" || c == "INC_FIND" ||
            c == "INC_CLOSE" || c == "REQUEST")
            return 1;

        if (c == "CITY_LIST" || c == "CITY_PREORDER" ||
            c == "INC_LIST" || c == "INC_PREORDER" ||
            c == "PRIORITY_NEXT" || c == "PRIORITY_SERVE" ||
            c == "PRIORITY_COUNT" || c == "HASH_STATS")
            return 0;

        return -1;
    }

    string junctionLine(const Junction& j)
    {
        return "JUNCTION " + to_string(j.id) + " " +
            j.name + " " + j.type;
    }

    string incidentLine(const Incident& i)
    {
        return "INCIDENT " + to_string(i.id) +
            " junction=" + to_string(i.junctionID) +
            " category=" + i.category +
            " severity=" + to_string(i.severity) +
            " time=" + to_string(i.timestamp) +
            " status=" + i.status;
    }
	//reports error in loading files
    void loadError(const string& file, int ln, const string& reason)
    {
        cout << "ERROR " << file << ":" << ln << ": " << reason << "\n";
    }
    //reports error in data provided by user 

    void cmdError(int ln, const string& reason)
    {
        cout << "ERROR line " << ln << ": " << reason << "\n";
    }

}

// -------------------- Loading Junctions --------------------

void CityGrid::loadJunctions(const string& file, istream& in)
{
    string line;
    int ln = 0, acc = 0, rej = 0;

    while (getline(in, line))
    {
        ++ln;
        stripCR(line);

        if (trim(line).empty())
            continue;

        string f[3];
        int n = splitBar(line, f, 3);

        string reason;
        int id = 0;

        if (n != 3)
            reason = "wrong field count";

        else
        {
            for (int i = 0; i < 3; ++i)
                f[i] = trim(f[i]);

            if (!parseInt(f[0], 1, MAXID, id))
                reason = "invalid junction ID";

            else if (f[1].empty())
                reason = "empty name";

            else if (!validJType(f[2]))
                reason = "invalid type";

            else if (junctions.find(id))
                reason = "duplicate junction ID";
        }

        if (!reason.empty())
        {
            loadError(file, ln, reason);
            ++rej;
            continue;
        }

        Junction j = { id, f[1], f[2] };

        junctions.insert(id, j);
        ++acc;
    }

    cout << "LOAD " << file << ": " << acc
        << " accepted, " << rej << " rejected\n";
}

// -------------------- Loading Incidents --------------------

void CityGrid::loadIncidents(const string& file, istream& in)
{
    string line;
    int ln = 0, acc = 0, rej = 0;

    while (getline(in, line))
    {
        ++ln;
        stripCR(line);

        if (trim(line).empty())
            continue;

        string f[5];
        int n = splitBar(line, f, 5);

        string reason;
        int id = 0, jid = 0, sev = 0, ts = 0;

        if (n != 5)
            reason = "wrong field count";

        else
        {
            for (int i = 0; i < 5; ++i)
                f[i] = trim(f[i]);

            if (!parseInt(f[0], 1, MAXID, id))
                reason = "invalid incident ID";

            else if (!parseInt(f[1], 1, MAXID, jid))
                reason = "invalid junction ID";

            else if (!validCategory(f[2]))
                reason = "invalid category";

            else if (!parseInt(f[3], 1, 5, sev))
                reason = "invalid severity";

            else if (!parseInt(f[4], 0, MAXID, ts))
                reason = "invalid timestamp";

            else if (index.find(id))
                reason = "duplicate incident ID";

            else if (!junctions.find(jid))
                reason = "junction " + to_string(jid) + " not found";
        }

        if (!reason.empty())
        {
            loadError(file, ln, reason);
            ++rej;
            continue;
        }

        Incident* p = new Incident{ id, jid, f[2], sev, ts, "REPORTED" };

        incidents.insert(id, p);
        index.insert(id, p);

        ++acc;
    }

    cout << "LOAD " << file << ": " << acc
        << " accepted, " << rej << " rejected\n";
}

// -------------------- Script --------------------

void CityGrid::runScript(istream& in)
{
    string line;
    int ln = 0;

    while (getline(in, line))
    {
        ++ln;
        stripCR(line);

        string t = trim(line);

        if (t.empty() || t[0] == '#')
            continue;

        cout << "> " << t << "\n";

        string tok[8];
        int n = tokenize(t, tok, 8);

        execute(tok, n, ln);
    }
}

// -------------------- Close Incident --------------------

void CityGrid::closeIncident(int id)
{
    Incident** pp = index.find(id);

    if (!pp)
        return;

    if ((*pp)->status == "PENDING")
        desk.removeById(id);

    index.remove(id);
    incidents.remove(id);
}

// -------------------- Execute Commands --------------------

void CityGrid::execute(const string* tok, int n, int ln)
{
    const string& c = tok[0];

    int want = expectedArgs(c);

    if (want < 0)
    {
        cmdError(ln, "unknown command " + c);
        return;
    }

    if (n - 1 != want)
    {
        cmdError(ln, "wrong argument count");
        return;
    }

    if (c == "CITY_ADD")
    {
        int id;

        if (!parseInt(tok[1], 1, MAXID, id))
        {
            cmdError(ln, "invalid junction ID");
            return;
        }

        if (tok[2].find('|') != string::npos)
        {
            cmdError(ln, "invalid name");
            return;
        }

        if (!validJType(tok[3]))
        {
            cmdError(ln, "invalid type");
            return;
        }

        if (junctions.find(id))
        {
            cmdError(ln, "duplicate junction ID");
            return;
        }

        Junction j = { id, tok[2], tok[3] };

        junctions.insert(id, j);

        cout << "JUNCTION ADDED " << id << "\n";
    }

    else if (c == "CITY_FIND")
    {
        int id;

        if (!parseInt(tok[1], 1, MAXID, id))
        {
            cmdError(ln, "invalid junction ID");
            return;
        }

        Junction* j = junctions.find(id);

        if (!j)
        {
            cmdError(ln, "junction " + to_string(id) + " not found");
            return;
        }

        cout << junctionLine(*j) << "\n";
    }

    else if (c == "CITY_LIST")
    {
        cout << "JUNCTIONS " << junctions.size() << "\n";

        junctions.inorder([](const int&, const Junction& j)
            {
                cout << junctionLine(j) << "\n";
            });
    }

    else if (c == "CITY_PREORDER")
    {
        string out = "JUNCTION PREORDER";

        if (junctions.size() == 0)
            out += " EMPTY";

        junctions.preorder([&out](const int& k, const Junction&)
            {
                out += " " + to_string(k);
            });

        cout << out << "\n";
    }

    else if (c == "INC_REPORT")
    {
        int id, jid, sev, ts;

        if (!parseInt(tok[1], 1, MAXID, id))
        {
            cmdError(ln, "invalid incident ID");
            return;
        }

        if (!parseInt(tok[2], 1, MAXID, jid))
        {
            cmdError(ln, "invalid junction ID");
            return;
        }

        if (!validCategory(tok[3]))
        {
            cmdError(ln, "invalid category");
            return;
        }

        if (!parseInt(tok[4], 1, 5, sev))
        {
            cmdError(ln, "invalid severity");
            return;
        }

        if (!parseInt(tok[5], 0, MAXID, ts))
        {
            cmdError(ln, "invalid timestamp");
            return;
        }

        if (index.find(id))
        {
            cmdError(ln, "duplicate incident ID");
            return;
        }

        if (!junctions.find(jid))
        {
            cmdError(ln, "junction " + to_string(jid) + " not found");
            return;
        }

        Incident* p = new Incident{ id, jid, tok[3], sev, ts, "REPORTED" };

        incidents.insert(id, p);
        index.insert(id, p);

        cout << "INCIDENT REPORTED " << id << "\n";
    }

    else if (c == "INC_FIND" || c == "INC_CLOSE" || c == "REQUEST")
    {
        int id;

        if (!parseInt(tok[1], 1, MAXID, id))
        {
            cmdError(ln, "invalid incident ID");
            return;
        }

        Incident** pp = index.find(id);

        if (!pp)
        {
            cmdError(ln, "incident " + to_string(id) + " not found");
            return;
        }

        if (c == "INC_FIND")
        {
            cout << incidentLine(**pp) << "\n";
        }

        else if (c == "INC_CLOSE")
        {
            closeIncident(id);
            cout << "INCIDENT CLOSED " << id << "\n";
        }

        else
        {
            Incident* inc = *pp;

            if (inc->status == "PENDING")
            {
                cmdError(ln, "incident " + to_string(id) + " is already PENDING");
                return;
            }

            inc->status = "PENDING";
            desk.insert(inc);

            cout << "INCIDENT PENDING " << id << "\n";
        }
    }

    else if (c == "INC_LIST")
    {
        cout << "INCIDENTS " << incidents.size() << "\n";

        incidents.inorder([](const int&, Incident* const& p)
            {
                cout << incidentLine(*p) << "\n";
            });
    }

    else if (c == "INC_PREORDER")
    {
        string out = "INCIDENT PREORDER";

        if (incidents.size() == 0)
            out += " EMPTY";

        incidents.preorder([&out](const int& k, Incident* const&)
            {
                out += " " + to_string(k);
            });

        cout << out << "\n";
    }

    else if (c == "PRIORITY_NEXT")
    {
        if (desk.size() == 0)
            cout << "NO PENDING INCIDENTS\n";

        else
            cout << incidentLine(*desk.peek()) << "\n";
    }

    else if (c == "PRIORITY_SERVE")
    {
        if (desk.size() == 0)
        {
            cout << "NO PENDING INCIDENTS\n";
            return;
        }

        Incident* top = desk.extractMax();
        int id = top->id;

        index.remove(id);
        incidents.remove(id);

        cout << "INCIDENT SERVED " << id << "\n";
    }

    else if (c == "PRIORITY_COUNT")
    {
        cout << "PENDING " << desk.size() << "\n";
    }

    else if (c == "HASH_STATS")
    {
        cout << "HASH capacity=" << index.capacity()
            << " size=" << index.size() << "\n";
    }
}
