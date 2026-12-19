// Helper used by CORE_ACTION::RunAction (kept as an inline TU helper so the
// parser keeps the reference's quoted-token shape).
static bool ParseQuotedValue(char ** cursor, int * remain, char * out)
{
    char * v11 = *cursor;
    int v13 = 0;
    if (*v11 != '"')
    {
        char v12 = *v11;
        while (v12)
        {
            v12 = v11[++v13];
            if (v12 == '"')
                goto found1;
        }
        return false;
    }
found1:
    int v14 = v13 + 1;
    char * v16 = &v11[v14];
    if (*v16 != '"')
    {
        char v15 = *v16;
        while (v15)
        {
            v15 = v11[++v14];
            if (v15 == '"')
                goto found2;
        }
        return false;
    }
found2:
    v11[v14] = 0;
    *cursor = &v11[v14 + 1];
    strcpy(out, v16);
    *remain += -1 - v14;
    return true;
}

static int FindPlayerByName(CORE_ACTION * action, const char * name)
{
    for (int i = 0; i < action->m_playerCount; ++i)
    {
        if (!_strcmpi(action->m_players[i]->m_profile.name, name))
            return i;
    }
    return -1;
}
