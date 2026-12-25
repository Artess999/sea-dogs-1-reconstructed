// Helper used by CORE_ACTION::RunAction (kept as an inline TU helper so the
// parser keeps the reference's quoted-token shape).
static inline bool ParseQuotedValue(char **cursor, int *remain, char *out)
{
    char *token = *cursor;
    int length = 0;
    while (token[length] != '"')
    {
        if (!token[length])
            return false;
        ++length;
    }
    int valueEnd = length + 1;
    char *value = &token[valueEnd];
    while (token[valueEnd] != '"')
    {
        if (!token[valueEnd])
            return false;
        ++valueEnd;
    }
    token[valueEnd] = 0;
    *cursor = &token[valueEnd + 1];
    strcpy(out, value);
    *remain += -1 - valueEnd;
    return true;
}

static int FindPlayerByName(CORE_ACTION *action, const char *name)
{
    for (int i = 0; i < action->m_playerCount; ++i)
    {
        if (!_strcmpi(action->m_players[i]->m_profile.name, name))
            return i;
    }
    return -1;
}
