// Helper used by CORE_ACTION::RunAction (kept as an inline TU helper so the
// parser keeps the reference's quoted-token shape).
static inline bool ParseQuotedValue(char **cursor, int *remain, char *out)
{
    char *token = *cursor;
    int index = 0;
    while (token[index] != '"')
    {
        if (!token[index])
            return false;
        ++index;
    }
    ++index;
    char *value = &token[index];
    while (token[index] != '"')
    {
        if (!token[index])
            return false;
        ++index;
    }
    token[index] = 0;
    *cursor = &token[index + 1];
    strcpy(out, value);
    *remain += -1 - index;
    return true;
}

static int FindPlayerByName(CORE_ACTION *action, const char *name)
{
    for (int i = 0; i < action->m_playerCount; ++i)
    {
        if (!_strcmpi(action->m_players[i]->m_profile.m_name, name))
            return i;
    }
    return -1;
}
