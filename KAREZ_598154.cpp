#include <iostream>
#include <iomanip>
using namespace std;
const int MAXN = 30;
const int MAXR = 20;
const int MAXC = 24;
const int MAXB = 480;
const int MAXNR = 10;
const int MAXP = 45;
const int MAXW = 50;
const int LINE = 101;
const long long MODW = 1000003;
const int iN = 0, iPCT = 1, iVAR = 2, iM = 3, iQ = 4, iR = 5, iC = 6, iSM = 7,
          iDIR = 8, iKW = 9, iKB = 10, iNR = 11, iK = 12;

// ---------- random numbers and signature ----------
void addSig(long long &S, long long x) {
    S = (S * 31 + x) % 1000000007;
}

long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

long long rnd(long long &state, long long lo, long long hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

void startPart(long long &state, long long ID, int p) {
    state = ID * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// ---------- PART 0 ----------
void makeParams(long long ID, long long &N, long long &PCT, long long &VAR, long long &M,
                long long &Q, long long &R, long long &C, long long &SM, long long &DIR,
                long long &KW, long long &KB, long long &NR, long long &K) {
    N = 12 + ID % 7;
    PCT = 40 + ID % 31;
    VAR = ID % 2;
    M = 10 + ID % 6;
    Q = 12000 + 500 * (ID % 13);
    R = 12 + ID % 5;
    C = 16 + (ID / 10) % 7;
    SM = 5 + (ID / 100) % 3;
    DIR = ID % 8;
    KW = 2 + (ID / 1000) % 3;
    KB = 3 + (ID / 10000) % 4;
    NR = 6 + (ID / 7) % 3;
    K = 20 + ID % 11;
}

void paramArray(long long ID, long long par[]) {
    makeParams(ID, par[iN], par[iPCT], par[iVAR], par[iM], par[iQ], par[iR], par[iC],
               par[iSM], par[iDIR], par[iKW], par[iKB], par[iNR], par[iK]);
}

long long signatureP0(long long ID) {
    long long par[13], S = 0;
    paramArray(ID, par);
    for (int i = 0; i < 13; i++) addSig(S, par[i]);
    return S;
}

void printParams(long long ID) {
    long long par[13];
    paramArray(ID, par);
    const char names[13][5] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
    const char meaning[13][30] = {"number of mohallas", "percent available", "Policy A rule",
        "tanker requests", "tanker capacity", "map rows", "map columns", "smoothing rounds",
        "direction order", "number of wells", "number of rocks", "reservoirs", "walk length"};
    cout << "PART 0: personal parameters for ID " << ID << endl;
    for (int i = 0; i < 13; i++)
        cout << setw(4) << names[i] << " = " << setw(6) << par[i] << "   " << meaning[i] << endl;
    cout << "P0 SIGNATURE = " << signatureP0(ID) << endl;
}

// ---------- PART 1 ----------
void typeRules(int t, int &type, int &lo, int &hi, int &litres) {
    if (t <= 8)       { type = 1; lo = 50;  hi = 400;  litres = 120;  }
    else if (t <= 20) { type = 2; lo = 200; hi = 1500; litres = 20;   }
    else if (t <= 40) { type = 4; lo = 5;   hi = 60;   litres = 3000; }
    else              { type = 3; lo = 300; hi = 6000; litres = 75;   }
}

bool codeExists(char L1[], char L2[], int num[], int count, char a, char b, int c) {
    for (int i = 0; i < count; i++)
        if (L1[i] == a && L2[i] == b && num[i] == c) return true;
    return false;
}

void makeCode(long long &state, char L1[], char L2[], int num[], int count,
              char &a, char &b, int &c) {
    do {
        a = 'A' + rnd(state, 0, 25);
        b = 'A' + rnd(state, 0, 25);
        c = rnd(state, 100, 999);
    } while (codeExists(L1, L2, num, count, a, b, c));
}

void makeMohallas(long long ID, int N, int typ[], int sz[], char L1[], char L2[],
                  int num[], int LR[], int LC[], long long dem[]) {
    long long state;
    startPart(state, ID, 1);
    for (int i = 0; i < N; i++) {
        int t = rnd(state, 1, 100);
        int lo, hi, litres;
        typeRules(t, typ[i], lo, hi, litres);
        sz[i] = rnd(state, lo, hi);
        dem[i] = (long long)sz[i] * litres;
        makeCode(state, L1, L2, num, i, L1[i], L2[i], num[i]);
        LR[i] = rnd(state, 0, 99);
        LC[i] = rnd(state, 0, 99);
    }
}

void loadPeople(long long ID, int &N, int typ[], int sz[], char L1[], char L2[],
                int num[], int LR[], int LC[], long long dem[]) {
    long long par[13];
    paramArray(ID, par);
    N = par[iN];
    makeMohallas(ID, N, typ, sz, L1, L2, num, LR, LC, dem);
}

char typeLetter(int type) {
    if (type == 1) return 'H';
    if (type == 2) return 'S';
    if (type == 3) return 'R';
    return 'F';
}

long long totalDemand(int N, long long dem[]) {
    long long D = 0;
    for (int i = 0; i < N; i++) D += dem[i];
    return D;
}

long long signatureP1(int N, int typ[], int sz[], char L1[], char L2[], int num[],
                      int LR[], int LC[], long long dem[]) {
    long long S = 0;
    for (int i = 0; i < N; i++) {
        addSig(S, typ[i]);
        addSig(S, sz[i]);
        addSig(S, L1[i]);
        addSig(S, L2[i]);
        addSig(S, '-');
        addSig(S, num[i] / 100 + '0');
        addSig(S, num[i] / 10 % 10 + '0');
        addSig(S, num[i] % 10 + '0');
        addSig(S, LR[i]);
        addSig(S, LC[i]);
        addSig(S, dem[i]);
    }
    addSig(S, totalDemand(N, dem));
    return S;
}

void printPeople(int N, int typ[], int sz[], char L1[], char L2[], int num[],
                 int LR[], int LC[], long long dem[]) {
    cout << "PART 1: the people of the valley" << endl;
    cout << "No  Code    Type  Size  Demand    Location" << endl;
    for (int i = 0; i < N; i++) {
        cout << setw(2) << i + 1 << "  " << L1[i] << L2[i] << "-" << num[i] << "  "
             << typeLetter(typ[i]) << "  " << setw(6) << sz[i] << "  " << setw(8) << dem[i]
             << "  (" << LR[i] << ", " << LC[i] << ")" << endl;
    }
    int order[4] = {1, 2, 3, 4};
    for (int k = 0; k < 4; k++) {
        int count = 0;
        long long total = 0;
        for (int i = 0; i < N; i++)
            if (typ[i] == order[k]) { count++; total += dem[i]; }
        cout << typeLetter(order[k]) << ": " << count << " mohallas, demand " << total << endl;
    }
    cout << "Total demand D = " << totalDemand(N, dem) << endl;
    cout << "P1 SIGNATURE = " << signatureP1(N, typ, sz, L1, L2, num, LR, LC, dem) << endl;
}

void showPeople(long long ID) {
    int N, typ[MAXN], sz[MAXN], num[MAXN], LR[MAXN], LC[MAXN];
    char L1[MAXN], L2[MAXN];
    long long dem[MAXN];
    loadPeople(ID, N, typ, sz, L1, L2, num, LR, LC, dem);
    printPeople(N, typ, sz, L1, L2, num, LR, LC, dem);
}

long long partSignature1(long long ID) {
    int N, typ[MAXN], sz[MAXN], num[MAXN], LR[MAXN], LC[MAXN];
    char L1[MAXN], L2[MAXN];
    long long dem[MAXN];
    loadPeople(ID, N, typ, sz, L1, L2, num, LR, LC, dem);
    return signatureP1(N, typ, sz, L1, L2, num, LR, LC, dem);
}

// ---------- PART 2 ----------
long long availableWater(long long D, long long PCT) {
    return D * PCT / 100;
}

bool aComesFirst(int i, int j, int typ[], long long dem[], int VAR) {
    if (typ[i] != typ[j]) return typ[i] < typ[j];
    if (dem[i] != dem[j]) {
        if (VAR == 0) return dem[i] < dem[j];
        return dem[i] > dem[j];
    }
    return i < j;
}

void sortServingOrder(int N, int typ[], long long dem[], int VAR, int order[]) {
    for (int i = 0; i < N; i++) order[i] = i;
    for (int pos = 0; pos < N - 1; pos++) {
        int best = pos;
        for (int k = pos + 1; k < N; k++)
            if (aComesFirst(order[k], order[best], typ, dem, VAR)) best = k;
        int temp = order[pos]; order[pos] = order[best]; order[best] = temp;
    }
}

void policyA(int N, long long V, int order[], long long dem[], long long a[]) {
    long long left = V;
    for (int p = 0; p < N; p++) {
        int m = order[p];
        if (dem[m] <= left) a[m] = dem[m];
        else a[m] = left;
        left = left - a[m];
    }
}

void giveExtra(long long left, int N, int in[], long long rem[], long long out[]) {
    int given[MAXN];
    for (int i = 0; i < N; i++) given[i] = 0;
    for (long long e = 0; e < left; e++) {
        int best = -1;
        for (int i = 0; i < N; i++)
            if (in[i] == 1 && given[i] == 0 && (best == -1 || rem[i] > rem[best])) best = i;
        out[best]++;
        given[best] = 1;
    }
}

void shareProportional(long long W, int N, long long dem[], int in[], long long out[]) {
    long long Dp = 0, used = 0, rem[MAXN];
    for (int i = 0; i < N; i++) if (in[i] == 1) Dp += dem[i];
    for (int i = 0; i < N; i++) {
        out[i] = 0;
        rem[i] = 0;
        if (in[i] == 1 && Dp > 0) {
            out[i] = W * dem[i] / Dp;
            rem[i] = W * dem[i] % Dp;
            used += out[i];
        }
    }
    if (Dp > 0) giveExtra(W - used, N, in, rem, out);
}

void policyB(int N, long long V, long long dem[], long long b[]) {
    int everyone[MAXN];
    for (int i = 0; i < N; i++) everyone[i] = 1;
    shareProportional(V, N, dem, everyone, b);
}

void policyC(int N, long long V, int typ[], long long dem[], long long b[], long long c[]) {
    int rest[MAXN];
    long long hsDemand = 0, restDemand = 0, extra[MAXN];
    for (int i = 0; i < N; i++) {
        if (typ[i] <= 2) { hsDemand += dem[i]; rest[i] = 0; }
        else { restDemand += dem[i]; rest[i] = 1; }
    }
    if (hsDemand > V || restDemand == 0) {
        for (int i = 0; i < N; i++) c[i] = b[i];
        return;
    }
    shareProportional(V - hsDemand, N, dem, rest, extra);
    for (int i = 0; i < N; i++) {
        if (typ[i] <= 2) c[i] = dem[i];
        else c[i] = extra[i];
    }
}

void measures(int N, long long a[], long long d[], long long &FULL, long long &ZERO,
              long long &MINP, long long &AVGP) {
    FULL = 0;
    ZERO = 0;
    MINP = 100;
    long long sumP = 0;
    for (int i = 0; i < N; i++) {
        if (a[i] == d[i]) FULL++;
        if (a[i] == 0) ZERO++;
        long long pct = a[i] * 100 / d[i];
        if (pct < MINP) MINP = pct;
        sumP += pct;
    }
    AVGP = sumP / N;
}

void sortSmallToLarge(int N, long long arr[]) {
    for (int pos = 0; pos < N - 1; pos++) {
        int smallest = pos;
        for (int k = pos + 1; k < N; k++)
            if (arr[k] < arr[smallest]) smallest = k;
        long long temp = arr[pos]; arr[pos] = arr[smallest]; arr[smallest] = temp;
    }
}

int binaryCount(int N, long long sorted[], long long X, int &comps) {
    int lo = 0, hi = N;
    comps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comps++;
        if (sorted[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int linearCount(int N, long long sorted[], long long X, int &comps) {
    int pos = 0;
    comps = 0;
    while (pos < N) {
        comps++;
        if (sorted[pos] > X) break;
        pos++;
    }
    return pos;
}

long long signatureP2(int N, long long V, long long a[], long long b[], long long d[],
                      long long sorted[]) {
    long long S = 0, FULL, ZERO, MINP, AVGP;
    addSig(S, V);
    for (int i = 0; i < N; i++) addSig(S, a[i]);
    for (int i = 0; i < N; i++) addSig(S, b[i]);
    measures(N, a, d, FULL, ZERO, MINP, AVGP);
    addSig(S, FULL); addSig(S, ZERO); addSig(S, MINP); addSig(S, AVGP);
    measures(N, b, d, FULL, ZERO, MINP, AVGP);
    addSig(S, FULL); addSig(S, ZERO); addSig(S, MINP); addSig(S, AVGP);
    long long X[3] = {V / N, 50000, 250000};
    for (int k = 0; k < 3; k++) {
        int cb, cl;
        int answer = binaryCount(N, sorted, X[k], cb);
        linearCount(N, sorted, X[k], cl);
        addSig(S, X[k]); addSig(S, answer); addSig(S, cb); addSig(S, cl);
    }
    return S;
}

void printMeasures(char name, int N, long long a[], long long d[]) {
    long long FULL, ZERO, MINP, AVGP;
    measures(N, a, d, FULL, ZERO, MINP, AVGP);
    cout << "Policy " << name << ": FULL " << FULL << ", ZERO " << ZERO
         << ", MIN% " << MINP << ", AVG% " << AVGP << endl;
}

void printShare(int N, long long V, int order[], long long d[], long long a[], long long b[],
                long long c[], long long sorted[]) {
    cout << "PART 2: sharing the water fairly" << endl;
    cout << "V = " << V << endl << "Policy A order:";
    for (int p = 0; p < N; p++) cout << " " << order[p] + 1;
    cout << endl << "No  Demand     A         B         C" << endl;
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << setw(9) << d[i] << setw(10) << a[i]
             << setw(10) << b[i] << setw(10) << c[i] << endl;
    printMeasures('A', N, a, d);
    printMeasures('B', N, b, d);
    printMeasures('C', N, c, d);
    long long X[3] = {V / N, 50000, 250000};
    for (int k = 0; k < 3; k++) {
        int cb, cl;
        int ansB = binaryCount(N, sorted, X[k], cb);
        int ansL = linearCount(N, sorted, X[k], cl);
        cout << "X = " << X[k] << ": binary " << ansB << " (" << cb << " comparisons), linear "
             << ansL << " (" << cl << " comparisons)" << endl;
    }
    cout << "P2 SIGNATURE = " << signatureP2(N, V, a, b, d, sorted) << endl;
}

void loadShare(long long ID, int &N, long long &V, int typ[], long long dem[], int order[],
               long long a[], long long b[], long long c[], long long sorted[]) {
    int sz[MAXN], num[MAXN], LR[MAXN], LC[MAXN];
    char L1[MAXN], L2[MAXN];
    long long par[13];
    loadPeople(ID, N, typ, sz, L1, L2, num, LR, LC, dem);
    paramArray(ID, par);
    V = availableWater(totalDemand(N, dem), par[iPCT]);
    sortServingOrder(N, typ, dem, par[iVAR], order);
    policyA(N, V, order, dem, a);
    policyB(N, V, dem, b);
    policyC(N, V, typ, dem, b, c);
    for (int i = 0; i < N; i++) sorted[i] = dem[i];
    sortSmallToLarge(N, sorted);
}

void showShare(long long ID) {
    int N, typ[MAXN], order[MAXN];
    long long V, dem[MAXN], a[MAXN], b[MAXN], c[MAXN], sorted[MAXN];
    loadShare(ID, N, V, typ, dem, order, a, b, c, sorted);
    printShare(N, V, order, dem, a, b, c, sorted);
}

long long partSignature2(long long ID) {
    int N, typ[MAXN], order[MAXN];
    long long V, dem[MAXN], a[MAXN], b[MAXN], c[MAXN], sorted[MAXN];
    loadShare(ID, N, V, typ, dem, order, a, b, c, sorted);
    return signatureP2(N, V, a, b, dem, sorted);
}

// ---------- PART 3 ----------
void makeRequests(long long ID, int M, int s[], int p[]) {
    long long state;
    startPart(state, ID, 3);
    for (int j = 0; j < M; j++) {
        s[j] = rnd(state, 10, 90) * 100;
        p[j] = rnd(state, 1, 9);
    }
}

void makeSuffix(int M, int p[], int sufP[]) {
    sufP[M] = 0;
    for (int i = M - 1; i >= 0; i--) sufP[i] = sufP[i + 1] + p[i];
}

bool isBetter(int P, long long L, int bestP, long long bestL) {
    if (P > bestP) return true;
    if (P == bestP && L < bestL) return true;
    return false;
}

void searchGroup(int version, int idx, int M, long long Q, int s[], int p[], int sufP[],
                 int cur[], long long L, int P, int bestSel[], long long &bestL, int &bestP,
                 long long &calls) {
    calls++;
    if (version == 3 && P + sufP[idx] < bestP) return;
    if (idx == M) {
        if (L <= Q && isBetter(P, L, bestP, bestL)) {
            bestP = P;
            bestL = L;
            for (int i = 0; i < M; i++) bestSel[i] = cur[i];
        }
        return;
    }
    if (version == 1 || L + s[idx] <= Q) {
        cur[idx] = 1;
        searchGroup(version, idx + 1, M, Q, s, p, sufP, cur, L + s[idx], P + p[idx],
                    bestSel, bestL, bestP, calls);
        cur[idx] = 0;
    }
    searchGroup(version, idx + 1, M, Q, s, p, sufP, cur, L, P,
                bestSel, bestL, bestP, calls);
}

void runVersion(int version, int M, long long Q, int s[], int p[], int bestSel[],
                long long &bestL, int &bestP, long long &calls) {
    int sufP[MAXN + 1], cur[MAXN];
    makeSuffix(M, p, sufP);
    for (int i = 0; i < M; i++) { cur[i] = 0; bestSel[i] = 0; }
    bestL = 0;
    bestP = 0;
    calls = 0;
    searchGroup(version, 0, M, Q, s, p, sufP, cur, 0, 0, bestSel, bestL, bestP, calls);
}

bool sameGroup(int M, int selA[], int selB[]) {
    for (int i = 0; i < M; i++)
        if (selA[i] != selB[i]) return false;
    return true;
}

void printGroup(int M, int sel[]) {
    for (int i = 0; i < M; i++)
        if (sel[i] == 1) cout << " " << i + 1;
}

void addGroupSig(long long &S, int M, int sel[]) {
    for (int i = 0; i < M; i++)
        if (sel[i] == 1) addSig(S, i + 1);
}

long long tankerSignature(int M, long long Q, int s[], int p[]) {
    int sel1[MAXN], sel2[MAXN], sel3[MAXN], selT[MAXN];
    long long L1b, L2b, L3b, LT, c1, c2, c3, cT, S = 0, Q4 = 0;
    int P1b, P2b, P3b, PT;
    runVersion(1, M, Q, s, p, sel1, L1b, P1b, c1);
    runVersion(2, M, Q, s, p, sel2, L2b, P2b, c2);
    runVersion(3, M, Q, s, p, sel3, L3b, P3b, c3);
    for (int i = 0; i < 4; i++) Q4 += s[i];
    Q4 = Q4 / 2;
    runVersion(2, 4, Q4, s, p, selT, LT, PT, cT);
    for (int j = 0; j < M; j++) { addSig(S, s[j]); addSig(S, p[j]); }
    addGroupSig(S, M, sel1);
    addSig(S, P1b); addSig(S, L1b);
    addSig(S, c1); addSig(S, c2); addSig(S, c3);
    addSig(S, Q4);
    addGroupSig(S, 4, selT);
    addSig(S, PT); addSig(S, LT); addSig(S, cT);
    return S;
}

void printTanker(int M, long long Q, int s[], int p[]) {
    int sel1[MAXN], sel2[MAXN], sel3[MAXN], selT[MAXN];
    long long L1b, L2b, L3b, LT, c1, c2, c3, cT, Q4 = 0;
    int P1b, P2b, P3b, PT;
    runVersion(1, M, Q, s, p, sel1, L1b, P1b, c1);
    runVersion(2, M, Q, s, p, sel2, L2b, P2b, c2);
    runVersion(3, M, Q, s, p, sel3, L3b, P3b, c3);
    for (int i = 0; i < 4; i++) Q4 += s[i];
    Q4 = Q4 / 2;
    runVersion(2, 4, Q4, s, p, selT, LT, PT, cT);
    cout << "PART 3: the emergency tanker" << endl;
    for (int j = 0; j < M; j++)
        cout << "Request " << j + 1 << ": " << s[j] << " litres, priority " << p[j] << endl;
    cout << "Best group:";
    printGroup(M, sel1);
    cout << " (" << L1b << " litres, priority " << P1b << ")" << endl;
    cout << "Calls: Version 1 = " << c1 << ", Version 2 = " << c2 << ", Version 3 = " << c3 << endl;
    bool same = sameGroup(M, sel1, sel2) && sameGroup(M, sel2, sel3);
    cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << endl;
    cout << "Small test: Q4 = " << Q4 << ", best group";
    printGroup(4, selT);
    cout << " (" << LT << " litres, priority " << PT << "), " << cT << " calls" << endl;
    cout << "P3 SIGNATURE = " << tankerSignature(M, Q, s, p) << endl;
}

void showTanker(long long ID) {
    long long par[13];
    int s[MAXN], p[MAXN];
    paramArray(ID, par);
    makeRequests(ID, par[iM], s, p);
    printTanker(par[iM], par[iQ], s, p);
}

long long partSignature3(long long ID) {
    long long par[13];
    int s[MAXN], p[MAXN];
    paramArray(ID, par);
    makeRequests(ID, par[iM], s, p);
    return tankerSignature(par[iM], par[iQ], s, p);
}

// ---------- PART 4 ----------
int absVal(int x) {
    if (x < 0) return -x;
    return x;
}

bool inside(int r, int c, int R, int C) {
    return r >= 0 && r < R && c >= 0 && c < C;
}

void makeHeights(long long &state, int R, int C, int h[][MAXC]) {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            h[i][j] = rnd(state, 0, 499);
}

void smoothOnce(int R, int C, int h[][MAXC]) {
    int nw[MAXR][MAXC];
    int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int sum = h[i][j], count = 1;
            for (int d = 0; d < 4; d++) {
                int ni = i + dr[d], nj = j + dc[d];
                if (inside(ni, nj, R, C)) { sum += h[ni][nj]; count++; }
            }
            nw[i][j] = sum / count;
        }
    }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            h[i][j] = nw[i][j];
}

void smoothAll(int R, int C, int h[][MAXC], int SM) {
    for (int round = 0; round < SM; round++) smoothOnce(R, C, h);
}

void addValley(long long &state, int R, int C, int h[][MAXC], int &cr, int &cc) {
    cr = rnd(state, 0, R - 1);
    cc = rnd(state, 0, C - 1);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            h[i][j] += 12 * (absVal(i - cr) + absVal(j - cc));
}

void markCells(long long &state, int R, int C, int kind[][MAXC], int howMany, int mark,
               int listR[], int listC[]) {
    for (int k = 0; k < howMany; k++) {
        int r, c;
        do {
            r = rnd(state, 0, R - 1);
            c = rnd(state, 0, C - 1);
        } while (kind[r][c] != 0);
        kind[r][c] = mark;
        listR[k] = r;
        listC[k] = c;
    }
}

void makeStorm(long long &state, int R, int C, int &sr, int &sc, int &P) {
    sr = rnd(state, 0, R - 1);
    sc = rnd(state, 0, C - 1);
    P = rnd(state, 60, 120);
}

int rainAt(int i, int j, int sr, int sc, int P, int kind[][MAXC]) {
    if (kind[i][j] == 2) return 0;
    int mm = P - 6 * (absVal(i - sr) + absVal(j - sc));
    if (mm < 0) return 0;
    return mm;
}

bool lowerNeighbour(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo,
                    int &nr, int &nc) {
    int ord[8][4] = {{0,1,2,3},{1,2,3,0},{2,3,0,1},{3,0,1,2},
                     {0,3,2,1},{3,2,1,0},{2,1,0,3},{1,0,3,2}};
    int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    int lowest = h[r][c];
    bool found = false;
    for (int k = 0; k < 4; k++) {
        int d = ord[dirNo][k];
        int ni = r + dr[d], nj = c + dc[d];
        if (inside(ni, nj, R, C) && kind[ni][nj] != 2 && h[ni][nj] < lowest) {
            lowest = h[ni][nj];
            nr = ni;
            nc = nj;
            found = true;
        }
    }
    return found;
}

void sinkWithMemory(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo,
                    int memR[][MAXC], int memC[][MAXC], int &sr, int &sc, long long &calls) {
    calls++;
    if (memR[r][c] != -1) {
        sr = memR[r][c];
        sc = memC[r][c];
        return;
    }
    int nr, nc;
    if (kind[r][c] == 1 || !lowerNeighbour(r, c, R, C, h, kind, dirNo, nr, nc)) {
        sr = r;
        sc = c;
    } else {
        sinkWithMemory(nr, nc, R, C, h, kind, dirNo, memR, memC, sr, sc, calls);
    }
    memR[r][c] = sr;
    memC[r][c] = sc;
}

void sinkNoMemory(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo,
                  int &sr, int &sc, long long &calls) {
    calls++;
    int nr, nc;
    if (kind[r][c] == 1 || !lowerNeighbour(r, c, R, C, h, kind, dirNo, nr, nc)) {
        sr = r;
        sc = c;
    } else {
        sinkNoMemory(nr, nc, R, C, h, kind, dirNo, sr, sc, calls);
    }
}

void findAllSinks(int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo,
                  int sinkRof[][MAXC], int sinkCof[][MAXC], long long &callsMem, long long &callsNo) {
    int memR[MAXR][MAXC], memC[MAXR][MAXC];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { memR[i][j] = -1; memC[i][j] = -1; }
    callsMem = 0;
    callsNo = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (kind[i][j] == 2) continue;
            int a, b, x, y;
            sinkWithMemory(i, j, R, C, h, kind, dirNo, memR, memC, a, b, callsMem);
            sinkNoMemory(i, j, R, C, h, kind, dirNo, x, y, callsNo);
            sinkRof[i][j] = a;
            sinkCof[i][j] = b;
        }
    }
}

int collectSinks(int R, int C, int kind[][MAXC], int sinkRof[][MAXC], int sinkCof[][MAXC],
                 int listR[], int listC[]) {
    int n = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (kind[i][j] != 2 && sinkRof[i][j] == i && sinkCof[i][j] == j) {
                listR[n] = i;
                listC[n] = j;
                n++;
            }
    return n;
}

bool sinkComesFirst(int r1, int c1, int r2, int c2, int h[][MAXC]) {
    if (h[r1][c1] != h[r2][c2]) return h[r1][c1] < h[r2][c2];
    if (r1 != r2) return r1 < r2;
    return c1 < c2;
}

void sortSinks(int n, int listR[], int listC[], int h[][MAXC]) {
    for (int pos = 0; pos < n - 1; pos++) {
        int best = pos;
        for (int k = pos + 1; k < n; k++)
            if (sinkComesFirst(listR[k], listC[k], listR[best], listC[best], h)) best = k;
        int tr = listR[pos]; listR[pos] = listR[best]; listR[best] = tr;
        int tc = listC[pos]; listC[pos] = listC[best]; listC[best] = tc;
    }
}

char basinLetter(int index) {
    if (index < 26) return 'A' + index;
    if (index < 52) return 'a' + (index - 26);
    return '*';
}

void assignBasins(int R, int C, int kind[][MAXC], int sinkRof[][MAXC], int sinkCof[][MAXC],
                  int n, int listR[], int listC[], int basinOf[][MAXC]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            basinOf[i][j] = -1;
            if (kind[i][j] == 2) continue;
            for (int b = 0; b < n; b++)
                if (listR[b] == sinkRof[i][j] && listC[b] == sinkCof[i][j]) basinOf[i][j] = b;
        }
    }
}

void basinTotals(int R, int C, int kind[][MAXC], int basinOf[][MAXC], int n, int sr, int sc, int P,
                 int cells[], long long water[]) {
    for (int b = 0; b < n; b++) { cells[b] = 0; water[b] = 0; }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (basinOf[i][j] == -1) continue;
            cells[basinOf[i][j]]++;
            water[basinOf[i][j]] += rainAt(i, j, sr, sc, P, kind);
        }
    }
    for (int b = 0; b < n; b++) water[b] = water[b] * 200;
}

char arrowAt(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo) {
    if (kind[r][c] == 2) return '#';
    if (kind[r][c] == 1) return 'W';
    int nr, nc;
    if (!lowerNeighbour(r, c, R, C, h, kind, dirNo, nr, nc)) return 'o';
    if (nr < r) return '^';
    if (nc > c) return '>';
    if (nr > r) return 'v';
    return '<';
}

void printHeights(int R, int C, int h[][MAXC]) {
    cout << "Height map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << setw(5) << h[i][j];
        cout << endl;
    }
}

void printFlow(int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo) {
    cout << "Flow map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << arrowAt(i, j, R, C, h, kind, dirNo) << " ";
        cout << endl;
    }
}

void printBasinMap(int R, int C, int basinOf[][MAXC]) {
    cout << "Basin map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (basinOf[i][j] == -1) cout << "# ";
            else cout << basinLetter(basinOf[i][j]) << " ";
        }
        cout << endl;
    }
}

void printBasinTable(int n, int listR[], int listC[], int h[][MAXC], int kind[][MAXC],
                     int cells[], long long water[]) {
    cout << "Basin  Sink(r,c)  Height  Type     Cells  Water(litres)" << endl;
    for (int b = 0; b < n; b++) {
        cout << setw(3) << basinLetter(b) << "    (" << listR[b] << "," << listC[b] << ")  "
             << setw(6) << h[listR[b]][listC[b]] << "  ";
        if (kind[listR[b]][listC[b]] == 1) cout << "WELL     ";
        else cout << "NATURAL  ";
        cout << setw(5) << cells[b] << "  " << water[b] << endl;
    }
}

long long signatureP4(int R, int C, int h[][MAXC], int basinOf[][MAXC], int n, int listR[],
                      int listC[], int cells[], long long water[], long long callsMem,
                      long long callsNo) {
    long long S = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) addSig(S, h[i][j]);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (basinOf[i][j] == -1) addSig(S, '#');
            else addSig(S, basinLetter(basinOf[i][j]));
        }
    }
    for (int b = 0; b < n; b++) {
        addSig(S, listR[b]); addSig(S, listC[b]);
        addSig(S, cells[b]); addSig(S, water[b]);
    }
    addSig(S, callsMem);
    addSig(S, callsNo);
    return S;
}


void buildValley(long long ID, long long par[], int h[][MAXC], int kind[][MAXC], int wr[],
                 int wc[], int rr[], int rc[], int &cr, int &cc, int &sr, int &sc, int &P) {
    int R = par[iR], C = par[iC];
    long long state;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) kind[i][j] = 0;
    startPart(state, ID, 4);
    makeHeights(state, R, C, h);
    smoothAll(R, C, h, par[iSM]);
    addValley(state, R, C, h, cr, cc);
    markCells(state, R, C, kind, par[iKW], 1, wr, wc);
    markCells(state, R, C, kind, par[iKB], 2, rr, rc);
    makeStorm(state, R, C, sr, sc, P);
}

void analyseCore(int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo, int sr, int sc, int P,
                 int basinOf[][MAXC], int listR[], int listC[], int cells[], long long water[],
                 int &n, long long &callsMem, long long &callsNo) {
    int sinkRof[MAXR][MAXC], sinkCof[MAXR][MAXC];
    findAllSinks(R, C, h, kind, dirNo, sinkRof, sinkCof, callsMem, callsNo);
    n = collectSinks(R, C, kind, sinkRof, sinkCof, listR, listC);
    sortSinks(n, listR, listC, h);
    assignBasins(R, C, kind, sinkRof, sinkCof, n, listR, listC, basinOf);
    basinTotals(R, C, kind, basinOf, n, sr, sc, P, cells, water);
}

void printAnalysis(int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo, int basinOf[][MAXC],
                   int n, int listR[], int listC[], int cells[], long long water[],
                   long long callsMem, long long callsNo, bool full) {
    if (full) printHeights(R, C, h);
    printFlow(R, C, h, kind, dirNo);
    printBasinMap(R, C, basinOf);
    printBasinTable(n, listR, listC, h, kind, cells, water);
    cout << "Calls with memory: " << callsMem << ", without memory: " << callsNo << endl;
    if (full)
        cout << "P4 SIGNATURE = " << signatureP4(R, C, h, basinOf, n, listR, listC, cells, water,
                                                  callsMem, callsNo) << endl;
}

void analyseMap(int R, int C, int h[][MAXC], int kind[][MAXC], int dirNo, int sr, int sc, int P,
                bool full) {
    int basinOf[MAXR][MAXC], listR[MAXB], listC[MAXB], cells[MAXB], n;
    long long water[MAXB], callsMem, callsNo;
    analyseCore(R, C, h, kind, dirNo, sr, sc, P, basinOf, listR, listC, cells, water, n,
                callsMem, callsNo);
    printAnalysis(R, C, h, kind, dirNo, basinOf, n, listR, listC, cells, water, callsMem,
                  callsNo, full);
}

void printListLine(const char name[], int howMany, int listR[], int listC[]) {
    cout << name;
    for (int i = 0; i < howMany; i++) cout << " (" << listR[i] << "," << listC[i] << ")";
    cout << endl;
}

void showMap(long long ID) {
    long long par[13];
    int h[MAXR][MAXC], kind[MAXR][MAXC], wr[10], wc[10], rr[10], rc[10], cr, cc, sr, sc, P;
    paramArray(ID, par);
    buildValley(ID, par, h, kind, wr, wc, rr, rc, cr, cc, sr, sc, P);
    cout << "PART 4: the rain map" << endl;
    cout << "Valley centre (" << cr << "," << cc << "), storm centre (" << sr << "," << sc
         << ") with P = " << P << endl;
    printListLine("Wells:", par[iKW], wr, wc);
    printListLine("Rocks:", par[iKB], rr, rc);
    analyseMap(par[iR], par[iC], h, kind, par[iDIR], sr, sc, P, true);
}

long long partSignature4(long long ID) {
    long long par[13], water[MAXB], callsMem, callsNo;
    int h[MAXR][MAXC], kind[MAXR][MAXC], wr[10], wc[10], rr[10], rc[10], cr, cc, sr, sc, P;
    int basinOf[MAXR][MAXC], listR[MAXB], listC[MAXB], cells[MAXB], n;
    paramArray(ID, par);
    buildValley(ID, par, h, kind, wr, wc, rr, rc, cr, cc, sr, sc, P);
    analyseCore(par[iR], par[iC], h, kind, par[iDIR], sr, sc, P, basinOf, listR, listC, cells,
                water, n, callsMem, callsNo);
    return signatureP4(par[iR], par[iC], h, basinOf, n, listR, listC, cells, water, callsMem,
                       callsNo);
}

// ---------- PART 5 ----------
void makePipes(long long ID, int NR, int A[][MAXNR]) {
    long long state;
    startPart(state, ID, 5);
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) A[i][j] = 0;
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (rnd(state, 1, 100) <= 40) {
                A[u][v] = 1;
                A[v][u] = 1;
            }
        }
    }
    for (int v = 1; v < NR; v++) {
        bool hasPipe = false;
        for (int u = 0; u < v; u++)
            if (A[u][v] == 1) hasPipe = true;
        if (!hasPipe) {
            A[v - 1][v] = 1;
            A[v][v - 1] = 1;
        }
    }
}

int buildPipeList(int NR, int A[][MAXNR], int pu[], int pv[]) {
    int count = 0;
    for (int u = 0; u < NR; u++)
        for (int v = u + 1; v < NR; v++)
            if (A[u][v] == 1) {
                pu[count] = u;
                pv[count] = v;
                count++;
            }
    return count;
}

int pipesAt(int NR, int A[][MAXNR], int i) {
    int total = 0;
    for (int j = 0; j < NR; j++) total += A[i][j];
    return total;
}

void multiplyMod(int NR, long long X[][MAXNR], long long Y[][MAXNR], long long Z[][MAXNR],
                 long long &count) {
    long long T[MAXNR][MAXNR];
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            long long sum = 0;
            for (int k = 0; k < NR; k++) sum = (sum + X[i][k] * Y[k][j]) % MODW;
            T[i][j] = sum;
        }
    }
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) Z[i][j] = T[i][j];
    count++;
}

void copyMatrix(int NR, long long from[][MAXNR], long long to[][MAXNR]) {
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) to[i][j] = from[i][j];
}

void powerRepeated(int NR, long long A[][MAXNR], int K, long long W[][MAXNR], long long &mults) {
    mults = 0;
    copyMatrix(NR, A, W);
    for (int i = 1; i < K; i++) multiplyMod(NR, W, A, W, mults);
}

void powerRecursive(int NR, long long A[][MAXNR], int k, long long W[][MAXNR], long long &mults) {
    if (k == 1) {
        copyMatrix(NR, A, W);
        return;
    }
    long long H[MAXNR][MAXNR], P[MAXNR][MAXNR];
    powerRecursive(NR, A, k / 2, H, mults);
    multiplyMod(NR, H, H, P, mults);
    if (k % 2 == 1) multiplyMod(NR, P, A, P, mults);
    copyMatrix(NR, P, W);
}

void makeLaplacian(int NR, int A[][MAXNR], long long L[][MAXNR]) {
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            if (i == j) L[i][j] = pipesAt(NR, A, i);
            else if (A[i][j] == 1) L[i][j] = -1;
            else L[i][j] = 0;
        }
    }
}

long long determinant(long long m[][MAXNR], int s, long long &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0;
    for (int col = 0; col < s; col++) {
        long long sub[MAXNR][MAXNR];
        for (int i = 1; i < s; i++) {
            int jj = 0;
            for (int j = 0; j < s; j++) {
                if (j == col) continue;
                sub[i - 1][jj] = m[i][j];
                jj++;
            }
        }
        long long part = m[0][col] * determinant(sub, s - 1, calls);
        if (col % 2 == 0) total += part;
        else total -= part;
    }
    return total;
}

long long plansByDeterminant(int NR, int A[][MAXNR], long long &detCalls) {
    long long L[MAXNR][MAXNR];
    makeLaplacian(NR, A, L);
    detCalls = 0;
    return determinant(L, NR - 1, detCalls);
}

void visit(int NR, int node, int G[][MAXNR], bool seen[]) {
    seen[node] = true;
    for (int next = 0; next < NR; next++)
        if (G[node][next] == 1 && !seen[next]) visit(NR, next, G, seen);
}

bool groupConnects(int NR, int group[], int pu[], int pv[]) {
    int G[MAXNR][MAXNR];
    bool seen[MAXNR];
    for (int i = 0; i < NR; i++) {
        seen[i] = false;
        for (int j = 0; j < NR; j++) G[i][j] = 0;
    }
    for (int k = 0; k < NR - 1; k++) {
        G[pu[group[k]]][pv[group[k]]] = 1;
        G[pv[group[k]]][pu[group[k]]] = 1;
    }
    visit(NR, 0, G, seen);
    for (int i = 0; i < NR; i++)
        if (!seen[i]) return false;
    return true;
}

void chooseGroups(int NR, int np, int start, int picked, int group[], int pu[], int pv[],
                  long long &groups, long long &plans) {
    if (picked == NR - 1) {
        groups++;
        if (groupConnects(NR, group, pu, pv)) plans++;
        return;
    }
    for (int i = start; i < np; i++) {
        group[picked] = i;
        chooseGroups(NR, np, i + 1, picked + 1, group, pu, pv, groups, plans);
    }
}

void plansByGroups(int NR, int np, int pu[], int pv[], long long &groups, long long &plans) {
    int group[MAXNR];
    groups = 0;
    plans = 0;
    chooseGroups(NR, np, 0, 0, group, pu, pv, groups, plans);
}

long long signatureP5(int NR, int np, int pu[], int pv[], long long W[][MAXNR], long long m1,
                      long long m2, long long plansDet, long long detCalls, long long groups,
                      long long plansM2) {
    long long S = 0;
    addSig(S, NR);
    addSig(S, np);
    for (int k = 0; k < np; k++) { addSig(S, pu[k]); addSig(S, pv[k]); }
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) addSig(S, W[i][j]);
    addSig(S, m1); addSig(S, m2);
    addSig(S, plansDet); addSig(S, detCalls);
    addSig(S, groups); addSig(S, plansM2);
    return S;
}

void printPipeList(int np, int pu[], int pv[]) {
    cout << np << " pipes:";
    for (int k = 0; k < np; k++) cout << " " << char('A' + pu[k]) << char('A' + pv[k]);
    cout << endl;
}

void printMatrixInt(int NR, int A[][MAXNR]) {
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) cout << A[i][j] << " ";
        cout << endl;
    }
}

void printMatrixLong(int NR, long long W[][MAXNR]) {
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) cout << setw(8) << W[i][j];
        cout << endl;
    }
}

long long pipesSignature(int NR, int K, int A[][MAXNR]) {
    int pu[MAXP], pv[MAXP];
    long long Am[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR];
    long long m1, m2 = 0, detCalls, groups, plansM2;
    int np = buildPipeList(NR, A, pu, pv);
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) Am[i][j] = A[i][j];
    powerRepeated(NR, Am, K, W1, m1);
    powerRecursive(NR, Am, K, W2, m2);
    long long plansDet = plansByDeterminant(NR, A, detCalls);
    plansByGroups(NR, np, pu, pv, groups, plansM2);
    return signatureP5(NR, np, pu, pv, W1, m1, m2, plansDet, detCalls, groups, plansM2);
}

void printPipes(int NR, int K, int A[][MAXNR]) {
    int pu[MAXP], pv[MAXP];
    long long Am[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR], A2[MAXNR][MAXNR];
    long long m1, m2 = 0, dummy = 0, detCalls, groups, plansM2;
    int np = buildPipeList(NR, A, pu, pv);
    for (int i = 0; i < NR; i++)
        for (int j = 0; j < NR; j++) Am[i][j] = A[i][j];
    cout << "PART 5: connect the reservoirs" << endl;
    printPipeList(np, pu, pv);
    cout << "Matrix A:" << endl;
    printMatrixInt(NR, A);
    multiplyMod(NR, Am, Am, A2, dummy);
    cout << "Diagonal of A^2:";
    for (int i = 0; i < NR; i++) cout << " " << A2[i][i];
    cout << endl << "Pipes at each reservoir:";
    for (int i = 0; i < NR; i++) cout << " " << char('A' + i) << "=" << pipesAt(NR, A, i);
    cout << endl;
    powerRepeated(NR, Am, K, W1, m1);
    powerRecursive(NR, Am, K, W2, m2);
    cout << "Matrix W = A^" << K << " (mod 1000003):" << endl;
    printMatrixLong(NR, W1);
    cout << "Multiplications: Method 1 = " << m1 << ", Method 2 = " << m2 << endl;
    long long plansDet = plansByDeterminant(NR, A, detCalls);
    plansByGroups(NR, np, pu, pv, groups, plansM2);
    cout << "Plans by determinant: " << plansDet << " (det calls " << detCalls << ")" << endl;
    cout << "Plans by groups: " << plansM2 << " (groups checked " << groups << ")" << endl;
    cout << "P5 SIGNATURE = " << pipesSignature(NR, K, A) << endl;
}

void showPipes(long long ID) {
    long long par[13];
    int A[MAXNR][MAXNR];
    paramArray(ID, par);
    makePipes(ID, par[iNR], A);
    printPipes(par[iNR], par[iK], A);
}

long long partSignature5(long long ID) {
    long long par[13];
    int A[MAXNR][MAXNR];
    paramArray(ID, par);
    makePipes(ID, par[iNR], A);
    return pipesSignature(par[iNR], par[iK], A);
}

// Prints the plans of a small network typed by the user (TESTPIPES)
void printTestPipes(int n, int A[][MAXNR]) {
    int pu[MAXP], pv[MAXP];
    long long detCalls, groups, plansM2;
    int np = buildPipeList(n, A, pu, pv);
    printPipeList(np, pu, pv);
    long long plansDet = plansByDeterminant(n, A, detCalls);
    plansByGroups(n, np, pu, pv, groups, plansM2);
    cout << "Plans by determinant: " << plansDet << " (det calls " << detCalls << ")" << endl;
    cout << "Plans by groups: " << plansM2 << " (groups checked " << groups << ")" << endl;
}

// ---------- PART 6: text functions ----------
int textLength(const char t[]) {
    int n = 0;
    while (t[n] != '\0') n++;
    return n;
}

int textCompare(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
        i++;
    }
    if (a[i] == b[i]) return 0;
    if (a[i] == '\0') return -1;
    return 1;
}

void textCopy(const char from[], char to[]) {
    int i = 0;
    while (from[i] != '\0') {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}

void toUpperText(char t[]) {
    for (int i = 0; t[i] != '\0'; i++)
        if (t[i] >= 'a' && t[i] <= 'z') t[i] = t[i] - 'a' + 'A';
}

bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r';
}

bool hasText(const char line[]) {
    for (int i = 0; line[i] != '\0'; i++)
        if (!isSpace(line[i])) return true;
    return false;
}

int splitWords(const char line[], char words[][LINE]) {
    int count = 0, i = 0;
    while (line[i] != '\0' && count < MAXW) {
        while (isSpace(line[i])) i++;
        if (line[i] == '\0') break;
        int pos = 0;
        while (line[i] != '\0' && !isSpace(line[i])) {
            words[count][pos] = line[i];
            pos++;
            i++;
        }
        words[count][pos] = '\0';
        count++;
    }
    return count;
}

bool textToNumber(const char w[], long long &value) {
    int len = textLength(w);
    if (len == 0 || len > 9) return false;
    value = 0;
    for (int i = 0; i < len; i++) {
        if (w[i] < '0' || w[i] > '9') return false;
        value = value * 10 + (w[i] - '0');
    }
    return true;
}

int commandNumber(const char w[]) {
    const char names[15][10] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES",
                                "REPORT", "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN",
                                "HELP", "QUIT"};
    for (int i = 0; i < 15; i++)
        if (textCompare(w, names[i]) == 0) return i + 1;
    return 0;
}

// ---------- PART 6: SMS report ----------
char basinChar(int b) {
    if (b == -1) return '#';
    return basinLetter(b);
}

void appendText(char out[], int &pos, const char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        out[pos] = s[i];
        pos++;
    }
}

void appendNumber(char out[], int &pos, int value) {
    char tmp[12];
    int len = 0;
    if (value == 0) { tmp[0] = '0'; len = 1; }
    while (value > 0) {
        tmp[len] = '0' + value % 10;
        value = value / 10;
        len++;
    }
    for (int i = len - 1; i >= 0; i--) {
        out[pos] = tmp[i];
        pos++;
    }
}

void encodeRow(char row[], int C, char out[], int &pos) {
    int i = 0;
    while (i < C) {
        int j = i;
        while (j < C && row[j] == row[i]) j++;
        if (j - i > 1) appendNumber(out, pos, j - i);
        out[pos] = row[i];
        pos++;
        i = j;
    }
}

int buildReport(long long ID, int R, int C, int basinOf[][MAXC], char report[]) {
    int pos = 0;
    char row[MAXC];
    appendText(report, pos, "KAREZ");
    for (int k = 5; k >= 0; k--) {
        long long p10 = 1;
        for (int t = 0; t < k; t++) p10 = p10 * 10;
        report[pos] = '0' + ID / p10 % 10;
        pos++;
    }
    report[pos] = ':';
    pos++;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) row[j] = basinChar(basinOf[i][j]);
        encodeRow(row, C, report, pos);
        if (i < R - 1) { report[pos] = '/'; pos++; }
    }
    report[pos] = '\0';
    return pos;
}

long long reportHash(const char report[]) {
    long long h = 0;
    for (int i = 0; report[i] != '\0'; i++) h = (h * 131 + report[i]) % 1000000007;
    return h;
}

bool decodeReport(const char report[], int R, int C, char grid[][MAXC]) {
    int i = 0, row = 0, col = 0;
    while (report[i] != '\0' && report[i] != ':') i++;
    if (report[i] == '\0') return false;
    i++;
    while (report[i] != '\0') {
        if (report[i] == '/') {
            if (col != C) return false;
            row++;
            col = 0;
            i++;
            continue;
        }
        int count = 0;
        while (report[i] >= '0' && report[i] <= '9') {
            count = count * 10 + (report[i] - '0');
            i++;
        }
        if (count == 0) count = 1;
        if (report[i] == '\0') return false;
        for (int k = 0; k < count; k++) {
            if (row >= R || col >= C) return false;
            grid[row][col] = report[i];
            col++;
        }
        i++;
    }
    return row == R - 1 && col == C;
}

bool roundTripOk(const char report[], int R, int C, int basinOf[][MAXC]) {
    char grid[MAXR][MAXC];
    if (!decodeReport(report, R, C, grid)) return false;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (grid[i][j] != basinChar(basinOf[i][j])) return false;
    return true;
}

// ---------- PART 6: basin supply ----------
void cellBasins(int N, int R, int C, int LR[], int LC[], int basinOf[][MAXC], int mb[]) {
    for (int i = 0; i < N; i++) mb[i] = basinOf[LR[i] * R / 100][LC[i] * C / 100];
}

void supplyWater(int N, int n, int mb[], long long dem[], long long water[], long long got[],
                 long long left[]) {
    int in[MAXN];
    long long share[MAXN];
    for (int i = 0; i < N; i++) got[i] = 0;
    for (int b = 0; b < n; b++) {
        long long totalDem = 0;
        for (int i = 0; i < N; i++) {
            in[i] = (mb[i] == b) ? 1 : 0;
            if (in[i] == 1) totalDem += dem[i];
        }
        if (totalDem <= water[b]) {
            for (int i = 0; i < N; i++)
                if (in[i] == 1) got[i] = dem[i];
            left[b] = water[b] - totalDem;
        } else {
            shareProportional(water[b], N, dem, in, share);
            for (int i = 0; i < N; i++)
                if (in[i] == 1) got[i] = share[i];
            left[b] = 0;
        }
    }
}

void supplyTotals(int N, int n, int mb[], long long got[], long long left[],
                  long long &delivered, int &cutOff, long long &leftTotal) {
    delivered = 0;
    cutOff = 0;
    leftTotal = 0;
    for (int i = 0; i < N; i++) {
        delivered += got[i];
        if (mb[i] == -1) cutOff++;
    }
    for (int b = 0; b < n; b++) leftTotal += left[b];
}

void loadSupply(long long ID, int &N, int &R, int &C, char L1[], char L2[], int num[],
                long long dem[], int basinOf[][MAXC], char report[], int &repLen, int mb[],
                long long got[], long long &delivered, int &cutOff, long long &leftTotal) {
    long long par[13], water[MAXB], left[MAXB], callsMem, callsNo;
    int typ[MAXN], sz[MAXN], LR[MAXN], LC[MAXN];
    int h[MAXR][MAXC], kind[MAXR][MAXC], wr[10], wc[10], rr[10], rc[10], cr, cc, sr, sc, P;
    int listR[MAXB], listC[MAXB], cells[MAXB], n;
    loadPeople(ID, N, typ, sz, L1, L2, num, LR, LC, dem);
    paramArray(ID, par);
    R = par[iR];
    C = par[iC];
    buildValley(ID, par, h, kind, wr, wc, rr, rc, cr, cc, sr, sc, P);
    analyseCore(R, C, h, kind, par[iDIR], sr, sc, P, basinOf, listR, listC, cells, water, n,
                callsMem, callsNo);
    repLen = buildReport(ID, R, C, basinOf, report);
    cellBasins(N, R, C, LR, LC, basinOf, mb);
    supplyWater(N, n, mb, dem, water, got, left);
    supplyTotals(N, n, mb, got, left, delivered, cutOff, leftTotal);
}

long long signatureP6(int repLen, const char report[], int N, int mb[], long long got[],
                      long long delivered, long long leftTotal) {
    long long S = 0;
    addSig(S, repLen);
    addSig(S, (repLen + 159) / 160);
    addSig(S, reportHash(report));
    for (int i = 0; i < N; i++) {
        addSig(S, basinChar(mb[i]));
        addSig(S, got[i]);
    }
    addSig(S, delivered);
    addSig(S, leftTotal);
    return S;
}

void printSupply(int N, char L1[], char L2[], int num[], int mb[], long long dem[],
                 long long got[]) {
    cout << "No  Code    Basin  Demand    Received  Percent" << endl;
    for (int i = 0; i < N; i++) {
        cout << setw(2) << i + 1 << "  " << L1[i] << L2[i] << "-" << num[i] << "  "
             << setw(3) << basinChar(mb[i]) << "  " << setw(8) << dem[i] << "  "
             << setw(8) << got[i] << "  " << setw(4) << got[i] * 100 / dem[i] << "%";
        if (mb[i] == -1) cout << "  CUT OFF";
        cout << endl;
    }
}

void showReport(long long ID) {
    int N, R, C, repLen, cutOff, num[MAXN], mb[MAXN], basinOf[MAXR][MAXC];
    char L1[MAXN], L2[MAXN], report[700];
    long long dem[MAXN], got[MAXN], delivered, leftTotal;
    loadSupply(ID, N, R, C, L1, L2, num, dem, basinOf, report, repLen, mb, got, delivered,
               cutOff, leftTotal);
    cout << "PART 6: the SMS report and basin supply" << endl;
    cout << report << endl;
    cout << "Length " << repLen << ", SMS needed " << (repLen + 159) / 160 << ", hash "
         << reportHash(report) << endl;
    if (roundTripOk(report, R, C, basinOf)) cout << "ROUND TRIP: OK" << endl;
    else cout << "ROUND TRIP: FAILED" << endl;
    printSupply(N, L1, L2, num, mb, dem, got);
    cout << "Delivered " << delivered << " litres, cut off " << cutOff << ", water left "
         << leftTotal << " litres" << endl;
    cout << "P6 SIGNATURE = " << signatureP6(repLen, report, N, mb, got, delivered, leftTotal)
         << endl;
}

long long partSignature6(long long ID) {
    int N, R, C, repLen, cutOff, num[MAXN], mb[MAXN], basinOf[MAXR][MAXC];
    char L1[MAXN], L2[MAXN], report[700];
    long long dem[MAXN], got[MAXN], delivered, leftTotal;
    loadSupply(ID, N, R, C, L1, L2, num, dem, basinOf, report, repLen, mb, got, delivered,
               cutOff, leftTotal);
    return signatureP6(repLen, report, N, mb, got, delivered, leftTotal);
}

// ---------- PART 6: FIND ----------
void makeCodeText(char L1[], char L2[], int num[], int i, char out[]) {
    out[0] = L1[i];
    out[1] = L2[i];
    out[2] = '-';
    out[3] = '0' + num[i] / 100;
    out[4] = '0' + num[i] / 10 % 10;
    out[5] = '0' + num[i] % 10;
    out[6] = '\0';
}

void sortCodes(int N, char texts[][8], int order[]) {
    for (int i = 0; i < N; i++) order[i] = i;
    for (int pos = 0; pos < N - 1; pos++) {
        int best = pos;
        for (int k = pos + 1; k < N; k++)
            if (textCompare(texts[order[k]], texts[order[best]]) < 0) best = k;
        int temp = order[pos]; order[pos] = order[best]; order[best] = temp;
    }
}

int findCode(int N, char texts[][8], int order[], const char target[], int &comps) {
    int lo = 0, hi = N - 1;
    comps = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int cmp = textCompare(target, texts[order[mid]]);
        comps++;
        if (cmp == 0) return order[mid];
        if (cmp < 0) hi = mid - 1;
        else lo = mid + 1;
    }
    return -1;
}

void showFind(long long ID, const char code[]) {
    int N, typ[MAXN], sz[MAXN], num[MAXN], LR[MAXN], LC[MAXN], order[MAXN], comps;
    char L1[MAXN], L2[MAXN], texts[MAXN][8];
    long long dem[MAXN];
    loadPeople(ID, N, typ, sz, L1, L2, num, LR, LC, dem);
    for (int i = 0; i < N; i++) makeCodeText(L1, L2, num, i, texts[i]);
    sortCodes(N, texts, order);
    int found = findCode(N, texts, order, code, comps);
    if (found == -1) {
        cout << "NOT FOUND: " << code << " (" << comps << " comparisons)" << endl;
        return;
    }
    cout << "FOUND: mohalla " << found + 1 << " (" << texts[found] << "), type "
         << typeLetter(typ[found]) << ", size " << sz[found] << ", demand " << dem[found]
         << ", location (" << LR[found] << ", " << LC[found] << "), " << comps
         << " comparisons" << endl;
}

// ---------- PART 6: commands ----------
void printHelp() {
    cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code," << endl;
    cout << "          TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT" << endl;
}

void printSignatures(long long ID) {
    long long sig[7], S = 0;
    sig[0] = signatureP0(ID);
    sig[1] = partSignature1(ID);
    sig[2] = partSignature2(ID);
    sig[3] = partSignature3(ID);
    sig[4] = partSignature4(ID);
    sig[5] = partSignature5(ID);
    sig[6] = partSignature6(ID);
    for (int i = 0; i < 7; i++) {
        cout << "P" << i << " SIGNATURE = " << sig[i] << endl;
        addSig(S, sig[i]);
    }
    cout << "FINAL = " << S << endl;
}

void showAll(long long ID) {
    printParams(ID);
    showPeople(ID);
    showShare(ID);
    showTanker(ID);
    showMap(ID);
    showPipes(ID);
    showReport(ID);
    printSignatures(ID);
}

void setID(char words[][LINE], int count, long long &ID, bool &idSet) {
    long long value;
    if (count < 2) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    if (!textToNumber(words[1], value)) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    if (value > 999999) {
        cout << "ERROR: ID must be from 0 to 999999" << endl;
        return;
    }
    ID = value;
    idSet = true;
    printParams(ID);
}

bool readMapLines(int r, int c, int h[][MAXC]) {
    char line[LINE], words[MAXW][LINE];
    bool ok = true;
    for (int i = 0; i < r; i++) {
        if (!cin.getline(line, LINE)) {
            cout << "ERROR: missing value" << endl;
            return false;
        }
        cout << ">> " << line << endl;
        int count = splitWords(line, words);
        if (count < c) {
            cout << "ERROR: missing value" << endl;
            ok = false;
            continue;
        }
        for (int j = 0; j < c; j++) {
            long long v;
            if (textToNumber(words[j], v)) h[i][j] = v;
            else { cout << "ERROR: bad number" << endl; ok = false; break; }
        }
    }
    return ok;
}

void testMap(char words[][LINE], int count, long long ID) {
    long long r, c, par[13];
    int h[MAXR][MAXC], kind[MAXR][MAXC];
    if (count < 3) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    if (!textToNumber(words[1], r) || !textToNumber(words[2], c) || r < 1 || r > MAXR ||
        c < 1 || c > MAXC) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    if (!readMapLines(r, c, h)) return;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) kind[i][j] = 0;
    paramArray(ID, par);
    analyseMap(r, c, h, kind, par[iDIR], 0, 0, 0, false);
}

bool readPipeLines(int n, int m, int A[][MAXNR]) {
    char line[LINE], words[MAXW][LINE];
    bool ok = true;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) A[i][j] = 0;
    for (int k = 0; k < m; k++) {
        if (!cin.getline(line, LINE)) {
            cout << "ERROR: missing value" << endl;
            return false;
        }
        cout << ">> " << line << endl;
        int count = splitWords(line, words);
        if (count < 2) {
            cout << "ERROR: missing value" << endl;
            ok = false;
            continue;
        }
        toUpperText(words[0]);
        toUpperText(words[1]);
        int u = words[0][0] - 'A', v = words[1][0] - 'A';
        if (words[0][1] != '\0' || words[1][1] != '\0' || u < 0 || u >= n || v < 0 || v >= n || u == v) {
            cout << "ERROR: bad number" << endl;
            ok = false;
        } else {
            A[u][v] = 1;
            A[v][u] = 1;
        }
    }
    return ok;
}

void testPipes(char words[][LINE], int count) {
    long long n, m;
    int A[MAXNR][MAXNR];
    if (count < 3) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    if (!textToNumber(words[1], n) || !textToNumber(words[2], m) || n < 2 || n > MAXNR ||
        m > MAXP) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    if (!readPipeLines(n, m, A)) return;
    printTestPipes(n, A);
}

void runIdCommand(int cmd, char words[][LINE], int count, long long ID) {
    switch (cmd) {
 case 2: printParams(ID); break;
 case 3: showPeople(ID); break;
 case 4: showShare(ID); break;
 case 5: showTanker(ID); break;
        case 6: showMap(ID); break;
        case 7: showPipes(ID); break;
      case 8: showReport(ID); break;
        case 9:
     if (count < 2) cout << "ERROR: missing value" << endl;
      else { toUpperText(words[1]); showFind(ID, words[1]); }
            break;
        case 10: testMap(words, count, ID); break;
        case 11: testPipes(words, count); break;
        case 12: showAll(ID); break;
        case 13: printSignatures(ID); break;
    } } 

bool runCommand(const char line[], long long &ID, bool &idSet) {
    char words[MAXW][LINE];
    int count = splitWords(line, words);
    if (count == 0) return true;
    toUpperText(words[0]);
    int cmd = commandNumber(words[0]);
    if (cmd == 0) {
        cout << "ERROR: unknown command" << endl;
        return true;
    }
    if (cmd == 15) return false;
    if (cmd == 14) printHelp();
    else if (cmd == 1) setID(words, count, ID, idSet);
    else if (!idSet) cout << "ERROR: give ID first" << endl;
    else runIdCommand(cmd, words, count, ID);
    return true;
}

int main() {
    char line[LINE];
    long long ID = 0;
    bool idSet = false;
    cout << "KAREZ-26 by Sabeera Noor, CMS ID 598154" << endl;
    while (cin.getline(line, LINE)) {
        if (!hasText(line)) continue;
        cout << ">> " << line << endl;
        if (!runCommand(line, ID, idSet)) break;
    }
    return 0;
}
