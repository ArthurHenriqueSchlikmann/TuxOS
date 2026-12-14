#!/usr/bin/luajit

local Item = require("Itens")
local Inimigo = require("Inimigos")

local espada_base = Item:new("Espada Básica", "Espada", 10)
local virus = Inimigo:new("SFFJFSJHGS", 1, 1)