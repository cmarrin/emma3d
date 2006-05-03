
local package = package
module "ai"

function makeNextMove(self, emma)

	--print("WALKER:_makeNextMove")
	
	--print("WALKER: target: "..self.targetPoint)
	if ( self.targetPoint:equals(self.WALKER.translation) or ((self.offsetX==0) and (self.offsetZ==0)) ) then
		-- we have reached our destination
		-- generate another destination point
		self.targetPoint = { math.random(100)-50, -2, math.random(100)-50 }
		--print("WALKER: new destination: "..self.targetPoint)

		local delta = self.targetPoint - self.WALKER.translation
		--print("delta=", delta)
		
		if ( math.abs(delta.x) > math.abs(delta.z) ) then
			self.offsetX = 0.1*math.abs(delta.x)/delta.x
			self.offsetZ = delta.z/math.abs(delta.x*10)
		else
			self.offsetX = delta.x/math.abs(delta.z*10)
			self.offsetZ = 0.1*math.abs(delta.z)/delta.z
		end
		--print("X,Z offset = ",self.offsetX, " - ", self.offsetZ)
	end
	
	-- now move towards the target point
	
	self.WALKER.translation = { self.WALKER.translation.x + self.offsetX, -2, self.WALKER.translation.z + self.offsetZ }
	--print("WALKER: new position: "..self.WALKER.translation)
	
	-- now see if we will stepping on somebody else's toes
	-- go through all the objects
	-- and communicate with ONLY the ones that are very close to us
	-- the rest, we don't have to negotiate next position
	
	-- root.scene.  something...
end

return package.loaded.ai