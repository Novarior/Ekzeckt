// Signed distance drawing methods 
#ifdef GL_ES
precision mediump float;
#endif

uniform vec2 iResolution;
uniform float iTime;
#define SCALE 2

vec4 mainImage(vec4 fragColor,vec4 fragCoord){
    float dt = iTime*0.1;
    vec2 u = fragCoord.xy/4.;
    vec2 R = vec2(0.,iResolution.y+sin(dt)*8.24);
    vec2 p = 5.*( u+u+vec2(800.,cos((dt+1.)/1.0)*40.) - R ) / R.y;
    vec2 r = p-p;
    
    for(float f=1.; f < 4.; f *= 1.05 )	
		r += sin( p*f +dt) / f, p = p * mat2(8,6,-8,6)*.1 + r*.4;

    float l = length(r);
    fragColor = vec4(l*0.29, l*l*0.024, l*l*l*0.0016, 1.);
  
    return fragColor;
}

void main(){
    gl_FragColor=mainImage(gl_FragColor,gl_FragCoord);
}