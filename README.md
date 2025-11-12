# How this will work
There will need to be a config file read from, path can be passed in via args and it can be either json or yaml. Config defines things like shared colors and paths to config files and templates.
It reads all the template files, replaces the variables with the associated value, and saves it to the config file path overwriting what was there.

For each compatible software, create a .template file for the config.
