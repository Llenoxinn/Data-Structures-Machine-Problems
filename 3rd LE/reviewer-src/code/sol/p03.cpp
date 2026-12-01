int diameterHeightHelper(BTNode *n, int &bestDia) {
    if (n == NULL) return -1;
    int lh = diameterHeightHelper(n->left, bestDia);
    int rh = diameterHeightHelper(n->right, bestDia);
    int pathEdges = (lh + 1) + (rh + 1);
    if (pathEdges > bestDia) bestDia = pathEdges;
    return 1 + (lh > rh ? lh : rh);
}

// Diameter measured in number of edges on the longest path between any two nodes.
int treeDiameter(BTNode *r) {
    if (r == NULL) return 0;
    int bestDia = 0;
    diameterHeightHelper(r, bestDia);
    return bestDia;
}
