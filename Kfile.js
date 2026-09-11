let project = new Project("Pacman");
project.cppStd = 'c++11'

await project.addProject("./TheEngine");

project.addFile("Pacman/sources/**");
project.addIncludeDir("Pacman/includes/**");
project.addFile("Pacman/includes/**");

project.setDebugDir("Deployment");

project.flatten();

resolve(project);