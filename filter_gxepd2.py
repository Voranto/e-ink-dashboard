Import("env")

def skip_unused_epd(node):
    path = node.get_path().replace("\\", "/")
    if "GxEPD2/src/" in path:
        # Only compile the core GxEPD2.cpp and your exact 7.5" T7 driver
        if not (path.endswith("GxEPD2.cpp") or path.endswith("GxEPD2_750_T7.cpp")):
            return None
    return node

env.AddBuildMiddleware(skip_unused_epd)