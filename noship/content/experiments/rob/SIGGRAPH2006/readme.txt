Steps to convert TurboSquid model to an Emma model
1) download centropyge.rar (animated model) and textures.rar (different species textures)
    from TurboSquid
2) extract centropyge.max from centropyge.rar
    extract 11 directories of different species textures from textures.rar

-- Do the following setups once --
3) To incorporate the Ogre 3DSMax exporter module into Max
    download Ogre3DSExporter-1.0.6.zip from ogre3d.org
    extract into a tools subdirectory
	after removing preceding scripts from 3DSmax,
	copy tools/scripts/ogre/* and startup/* into C:/3dsmax7/scripts
	follow instructions in install.txt to initiate the ogre exporter interface in Max
4) To incorporate the Physique2Skin conversion utility into Max
    download the Physique To Skin conversion utility plugin from
    http://sparks.discreet.com/downloads/
	extract and copy the compiled plugin phy2skin.dlu into C:/3dsmax7/plugins
	
5) open centropyge.max in 3DSMax 7.
    - animation is contained within a Physique model.
	    for some reason, the Ogre mesh animation export MaxScript
		fails to access the entry point "physiqueOps.GetBoneCount",
		and bails.
	- the workaround described in the Ogre3DSExporter readme.html file
	   suggest the conversion from a Physique-based model to the more
	   basic Skinned model for export.
6) convert the model
	- select the entire model
	- discover the Physique2Skin plugin in the Max interface under
	    Utilities>More>Skinning Conversion Tool
		Under Skinning Options, hit the "Convert to Max Skin" button
		to convert to a skinned animation.
7) export the model
	- with the entire model still selected,
	- click the Ogre Exporter button on the top toolbar to bring up the
	    Ogre Exporter dialog.
	- under Mesh, click on Flip Normals.  Without this, Emma shows the fish
		inside out :{
	- under Animation, click on Export Skeleton,
	   change the final frame count to match the existing animation duration,
	   change the duration time to match this final frame count, a 10 fps,
	   name this animation "swim", and Add it to the list of animations.
	- under Material, click Export Material
    This process should produce 3 text files,
	centropyge.mesh.xml
	centropyge.skeleton.xml
	centropyge.material
8) unfortunately, the OgreExporter does not honor the revised time
	settings made under step 8 above :{.  Work around this by hand
	editing the output skeleton.xml file.  Change
		<animation name="swim" length="10.0">
	to
		<animation name="swim" length="6.0">
9) use C;/sourceOgre/ogrecommandlinetools/OgreXMLConverter.exe
    to convert each of the .xml files into their binary equivalents, one at a time
	centropyge.mesh
	centropyge.skeleton
