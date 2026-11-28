# The e-paper "sleep" notice: the text the panel keeps showing while
# the device is off. One tiny function so the message lives in a file
# of its own (notification_text.c) instead of somewhere inside the
# editor sources.
idf_component_register(
    SRCS "notification_text.c"
    INCLUDE_DIRS "include"
)
