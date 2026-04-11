typedef struct {
    int gcRuns;
    int totalFreed;
    int objectsVisited;
    int objectsFreed;
    int verbose;
    double markTime;
    double sweepTime;
    double totalPause;
    double maxPause;
    double totalGCTime;
} GCStats;