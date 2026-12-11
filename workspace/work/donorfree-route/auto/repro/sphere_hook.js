var seen={};
Interceptor.attach(ptr('0x5bac23'),{onEnter:function(){ this.o=this.context.edi; },
 onLeave:function(){} });
Interceptor.attach(ptr('0x5bac25'),function(){ var o=this.context.edi; var vt=o.readPointer(); var k=vt+':'+this.context.eax;
  if(seen[k]) return; seen[k]=1; var m=Process.findModuleByAddress(vt);
  send({hook:1,obj:o.toString(),vt:vt.toString(),vtmod:m?m.name:null,col:vt.sub(4).readPointer().toString(),ret:this.context.eax.toString()}); });
