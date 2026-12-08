local path = system.pathForFile( "script/main.txt", system.ResourceDirectory )
local file = io.open( path, "r" )
local main

if file then
	main = loadstring( file:read("*a") )
	io.close(file)
	main()
end
