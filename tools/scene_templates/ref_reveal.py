"""Transitions drawn as half of a pair (2026-12-03): in the source packs one element covers the screen and the
NEXT one uncovers it, so on its own a «cover» half ends with the screen covered and cuts back to the video, and an
«uncover» half starts covered. Here each half gets its other half from its own drawings played backwards:
END_COVERED (last drawing covers ≥ 90 %) are followed by their drawings reversed; START_COVERED are preceded by
them. ref_pack and build_vfx call prepare(mod) once per module, before reading TIMES / DRAWINGS*."""

END_COVERED = {'t50_e04', 't23_e19', 't32_e22', 't42_e19', 't32_e13', 't40_e24', 't45_e07', 't32_e21', 't42_e24', 't45_e05', 't32_e24', 't50_e01', 't21_e13', 't23_e13', 't40_e25', 't23_e15', 't40_e17', 't23_e16', 't40_e18', 't40_e26', 't42_e30', 't32_e19', 't45_e04', 't21_e08', 't21_e22', 't23_e12', 'y23_e21', 't42_e27', 't23_e22', 't42_e13', 't42_e29', 't23_e01', 't42_e10', 't40_e16', 't42_e06', 't40_e19', 't45_e02', 't40_e15', 't42_e23', 't23_e18', 't23_e20', 't40_e22', 't40_e10', 't32_e16', 't40_e23', 't42_e26', 't40_e21', 't50_e06', 't23_e14', 't42_e15', 't42_e28', 't32_e12', 't42_e21', 't23_e11', 't23_e21', 't42_e17', 't50_e08', 'y23_e23', 't42_e20', 't32_e14', 't42_e31', 't45_e09', 't32_e17', 't53_e01', 't42_e22', 't21_e07', 't42_e25', 't32_e18', 't32_e15', 't32_e20'}
START_COVERED = {'t50_e03', 't42_e11', 't40_e11', 'y23_e13', 't45_e06', 't50_e07', 't50_e05', 't45_e03', 't21_e23', 't32_e11', 't42_e16', 't45_e01', 't45_e08'}
# covered at both ends (a full page the whole time): left as they are
BOTH = {'t50_e02'}


def _key(mod):
    return getattr(mod, "_reveal_key", None)


def prepare(mod, key: str) -> None:
    """key: «<prefix>_<eNN>» of the module (e.g. t23_e13)."""
    if getattr(mod, "_reveal_done", False) or (key not in END_COVERED and key not in START_COVERED):
        return
    T = list(mod.TIMES)
    lists = [n for n in dir(mod) if n == "DRAWINGS" or n.startswith("DRAWINGS_")]
    steps = [T[i + 1] - T[i] for i in range(len(T) - 1)] or [1 / 30]
    if key in END_COVERED:
        # after the last drawing: the drawings before it, backwards, keeping their own spacing
        add_t = []
        t = T[-1]
        for d in reversed(steps):
            t += d
            add_t.append(t)
        mod.TIMES = T + add_t
        for n in lists:
            L = list(getattr(mod, n))
            setattr(mod, n, L + list(reversed(L[:-1])))
    else:
        # before the first drawing: the drawings after it, backwards
        add_t = []
        t = T[0]
        for d in steps:
            t -= d
            add_t.append(t)
        shift = T[0] - add_t[-1]                       # keep the first time where it was: shift everything later
        new_t = [x + shift for x in reversed(add_t)] + [x + shift for x in T]
        mod.TIMES = new_t
        for n in lists:
            L = list(getattr(mod, n))
            setattr(mod, n, list(reversed(L[1:])) + L)
        for name in ("TITLE",):
            tt = getattr(mod, name, None)
            if tt and "t_in" in tt:
                tt = dict(tt); tt["t_in"] = tt["t_in"] + shift
                if tt.get("t_out"):
                    tt["t_out"] = tt["t_out"] + shift
                setattr(mod, name, tt)
        if getattr(mod, "TITLES", None):
            mod.TITLES = [dict(x, t_in=x.get("t_in", T[0]) + shift, **({"t_out": x["t_out"] + shift} if x.get("t_out") else {}))
                          for x in mod.TITLES]
    mod._reveal_done = True
