"""Starting thresholds for the function-level acceptance gate.

The values are deliberately conservative and are calibrated against the
committed baseline in Task 10. Only a demonstrated false positive or false
negative should change one; record the reason next to the value when it does.
"""

from __future__ import annotations

#: Score band within one evidence class that still counts as a pairing tie.
#: Forwarded to ``pair_functions`` by the CLI; scores are fixed per evidence
#: class today, so the band becomes meaningful with calibrated evidence.
#: Calibrated 2026-11-07: kept. LOCATION's ambiguous rows are same-score
#: size-class ties over different bodies (0x100011C0 has eight candidates at
#: score 50); changing the band would not separate them.
AMBIGUITY_MARGIN = 5

#: Minimum normalized-pseudocode similarity for the weakest pairing evidence.
#: Forwarded to ``pair_functions`` by the CLI.
#: Calibrated 2026-11-07: kept. The only pseudo pair in the calibration set is
#: DIALOG 0x10005100 (paired at 0.85 and boundary-split by 0x10); no false pair
#: was demonstrated.
PSEUDO_SIMILARITY = 0.85

#: Recursion depth for nested data signatures.
#: Calibrated 2026-11-07: kept (design value); no depth/cycle false result was
#: observed in DIALOG, shadow or LOCATION.
MAX_DATA_DEPTH = 3

#: Largest unproven data object read by a signature.
#: Calibrated 2026-11-07: kept and now passed to ``datasig.signature`` (before
#: this task it read the module default directly). The concrete data
#: mismatches seen (DIALOG 0x1000F920/0x1000F948) used 16/64-byte windows, far
#: below the cap, so the cap did not cause them.
MAX_DATA_WINDOW = 4096

#: Largest jump table, in four-byte entries.
#: Calibrated 2026-11-07: kept. Every observed jump-table mask was
#: extent-unproven with zero entries (DIALOG/shadow 3 each, LOCATION 5), so the
#: cap was never reached and is not the reason they stay uncertain.
MAX_JUMP_TABLE = 2048

#: The 2019 access-window amendment (rule ``W`` of
#: ``docs/dmc2019-witness.md`` 1.3, accepted 2026-11-13). When a
#: witness-proven operand's object extent is not proven, the data comparison may
#: fall back to the bytes the instruction actually accesses
#: (``disasm.Operand.size``, 1/2/4/8/10/16) at the resolved target on both
#: sides. Equal accessed bytes verify a ``data-window`` mask; unequal bytes are
#: a proven difference. It makes no claim about bytes beyond the access width,
#: and no patch byte is ever compared. A proven unequal full extent still stays
#: DIFF: the window only answers when the extent comparison cannot.
ACCESS_WINDOW = True

#: The W5 staticness witness (``docs/dmc-v2-dump.md``, "Patch `.data` as a
#: staticness witness", 2026-11-13). For a witness-proven data target the
#: patch's file dword at the corresponding patch target classifies staticness:
#: when the recovered dword equals it, the value is the compile-time
#: initializer, so our build must reproduce it exactly. Equal -> a
#: ``static-witness`` mask; unequal (a scalar dword in a non-executable target)
#: -> a proven ``static-mismatch`` data gap; ``recovered != patch``, an
#: executable target or an address-valued dword falls through to the existing
#: rules. The patch never supplies a compared byte: the compared values are
#: recovered vs our.
STATIC_WITNESS = True
